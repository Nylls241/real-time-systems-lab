#!/usr/bin/env python3
"""Generate a human-readable PDF report for a simulated task schedule."""

import argparse
import json
import math
import shutil
import subprocess
import sys
import tempfile
from datetime import datetime
from pathlib import Path


PLOT_LEFT_CM = 4.4
PLOT_WIDTH_CM = 22.5
CHART_WINDOW_DEFAULT = 200
TASK_ROWS_PER_PAGE = 20
TASK_COLORS = (
    "blue!70!black",
    "red!70!black",
    "ForestGreen",
    "violet!70!black",
    "orange!90!black",
    "cyan!60!black",
    "magenta!65!black",
    "brown!70!black",
)


def latex_escape(text):
    replacements = {
        "\\": r"\textbackslash{}",
        "&": r"\&",
        "%": r"\%",
        "$": r"\$",
        "#": r"\#",
        "_": r"\_",
        "{": r"\{",
        "}": r"\}",
        "~": r"\textasciitilde{}",
        "^": r"\textasciicircum{}",
        "\n": " ",
        "\r": " ",
    }
    return "".join(replacements.get(character, character) for character in text)


def job_status(job, duration):
    completion = job["completion"]
    deadline = job["deadline"]
    if completion is not None:
        return "Met" if completion <= deadline else "Missed"
    if deadline <= duration:
        return "Missed (unfinished)"
    return "Unfinished (horizon)"


def deadline_counts(jobs, duration):
    counts = {"Met": 0, "Missed": 0, "Unfinished (horizon)": 0}
    for job in jobs:
        status = job_status(job, duration)
        counts["Missed" if status.startswith("Missed") else status] += 1
    return counts


def nice_tick_step(duration):
    raw_step = max(1.0, duration / 10.0)
    magnitude = 10 ** math.floor(math.log10(raw_step))
    return int(next(multiplier * magnitude
                    for multiplier in (1, 2, 5, 10)
                    if multiplier * magnitude >= raw_step))


def number(value):
    return f"{value:.4f}".rstrip("0").rstrip(".")


def chart_tex(data, window_start, window_end, task_rows, group_label=None):
    window_duration = window_end - window_start
    plot_end = PLOT_LEFT_CM + PLOT_WIDTH_CM
    row_step = min(2.4, 13.0 / len(task_rows))
    bar_height = min(1.0, row_step * 0.62)
    chart_top = len(task_rows) * row_step
    tick_step = nice_tick_step(window_duration)
    ticks = list(range(
        ((window_start + tick_step - 1) // tick_step) * tick_step,
        window_end,
        tick_step,
    ))
    if not ticks or ticks[0] != window_start:
        ticks.insert(0, window_start)
    if ticks[-1] != window_end:
        ticks.append(window_end)

    title = f"Execution Gantt chart: time [{window_start}, {window_end})"
    if group_label:
        title += f", task rows {group_label}"

    lines = [
        r"\clearpage",
        rf"\section*{{{title}}}",
        r"\begin{center}",
        r"\begin{tikzpicture}[x=1cm,y=1cm,font=\small]",
    ]

    for row_index, task in enumerate(task_rows):
        y = (len(task_rows) - 1 - row_index) * row_step
        lines.extend([
            rf"\fill[gray!7] ({number(PLOT_LEFT_CM)},{number(y - 0.04)}) rectangle "
            rf"({number(plot_end)},{number(y + bar_height + 0.04)});",
            rf"\node[anchor=east] at ({number(PLOT_LEFT_CM - 0.15)},{number(y + bar_height / 2)}) "
            rf"{{\scriptsize {latex_escape(task['name'])}}};",
        ])

    for tick in ticks:
        x = PLOT_LEFT_CM + (tick - window_start) * PLOT_WIDTH_CM / window_duration
        lines.extend([
            rf"\draw[gray!35] ({number(x)},-0.08) -- ({number(x)},{number(chart_top)});",
            rf"\node[anchor=north,font=\scriptsize] at ({number(x)},-0.12) {{{tick}}};",
        ])

    lines.append(
        rf"\draw[thick] ({number(PLOT_LEFT_CM)},-0.08) -- ({number(plot_end)},-0.08);"
    )

    for segment in data["execution_timeline"]:
        start = max(segment["start"], window_start)
        end = min(segment["end"], window_end)
        if start >= end:
            continue
        task_index = next(
            index for index, task in enumerate(task_rows)
            if task["name"] == segment["task"]
        )
        y = (len(task_rows) - 1 - task_index) * row_step
        x_start = PLOT_LEFT_CM + (start - window_start) * PLOT_WIDTH_CM / window_duration
        x_end = PLOT_LEFT_CM + (end - window_start) * PLOT_WIDTH_CM / window_duration
        color = TASK_COLORS[task_index % len(TASK_COLORS)]
        lines.append(
            rf"\draw[fill={color},draw=black!65] "
            rf"({number(x_start)},{number(y)}) rectangle "
            rf"({number(x_end)},{number(y + bar_height)});"
        )

    lines.extend([
        rf"\node[anchor=north] at ({number(PLOT_LEFT_CM + PLOT_WIDTH_CM / 2)},-0.48) "
        r"{Time (ms)};",
        r"\end{tikzpicture}",
        r"\end{center}",
    ])
    return "\n".join(lines)


def create_latex(data, scenario, window):
    duration = data["duration"]
    tasks = data["tasks"]
    jobs = data["jobs"]
    counts = deadline_counts(jobs, duration)
    evaluated = counts["Met"] + counts["Missed"]
    utilization = sum(task["execution_time"] / task["period"] for task in tasks)
    worst_response_by_task = {}
    for job in jobs:
        if job["completion"] is None:
            continue
        response = job["completion"] - job["release"]
        previous = worst_response_by_task.get(job["task"], 0)
        worst_response_by_task[job["task"]] = max(previous, response)
    worst_response = max(worst_response_by_task.values(), default=None)
    generated_at = datetime.now().astimezone().strftime("%Y-%m-%d %H:%M %Z")

    latex = [
        r"\documentclass[10pt,landscape]{article}",
        r"\usepackage[utf8]{inputenc}",
        r"\usepackage[T1]{fontenc}",
        r"\usepackage[a4paper,landscape,margin=10mm]{geometry}",
        r"\usepackage[dvipsnames]{xcolor}",
        r"\usepackage{tikz}",
        r"\usepackage{booktabs}",
        r"\usepackage{longtable}",
        r"\usepackage{array}",
        r"\setlength{\parindent}{0pt}",
        r"\begin{document}",
        r"\begin{center}",
        r"{\LARGE\bfseries Real-Time Scheduling Simulation Report}\\[3pt]",
        rf"Generated {latex_escape(generated_at)}",
        r"\end{center}",
        r"\vspace{4pt}",
        r"\textbf{Scenario:} " + latex_escape(str(scenario)) + r"\quad "
        r"\textbf{Policy:} " + latex_escape(data["algorithm"]) + r"\quad "
        r"\textbf{Simulated horizon:} " + str(duration) + r" ms",
        r"\section*{Decision summary}",
        rf"Jobs meeting their deadlines: {counts['Met']}. "
        rf"Deadline misses: {counts['Missed']}. "
        rf"Not yet due at the simulation horizon: {counts['Unfinished (horizon)']}.",
    ]

    if evaluated:
        miss_rate = 100.0 * counts["Missed"] / evaluated
        latex.append(
            rf"Observed deadline-miss rate among evaluated jobs: {miss_rate:.1f}\%."
        )
    else:
        latex.append("No job deadlines fell within the simulated horizon.")

    if worst_response is None:
        latex.append("No jobs completed, so no response time was observed.")
    else:
        latex.append(
            rf"Worst observed response time: {worst_response} ms."
        )

    latex.extend([
        rf"Total idealized processor utilization, $\sum C_i/T_i$: "
        rf"{utilization * 100:.1f}\%.",
        r"Utilization is a workload indicator, not by itself a schedulability proof "
        r"for constrained-deadline tasks.",
        r"\textbf{Interpretation:} zero simulated misses is evidence for this "
        r"modeled workload and horizon, not a guarantee for the deployed system.",
        r"\section*{Configured tasks}",
        r"\begin{longtable}{@{}p{0.28\textwidth}rrrrr@{}}",
        r"\toprule",
        r"Task & Period (ms) & Exec. budget (ms) & Deadline (ms) & Utilization & Worst response (ms) \\",
        r"\midrule",
        r"\endfirsthead",
        r"\toprule",
        r"Task & Period (ms) & Exec. budget (ms) & Deadline (ms) & Utilization & Worst response (ms) \\",
        r"\midrule",
        r"\endhead",
    ])

    for task in tasks:
        task_utilization = task["execution_time"] / task["period"] * 100
        task_response = worst_response_by_task.get(task["name"], "--")
        latex.append(
            f"{latex_escape(task['name'])} & {task['period']} & "
            f"{task['execution_time']} & {task['deadline']} & "
            f"{task_utilization:.1f}\\% & {task_response} \\\\"
        )
    latex.extend([r"\bottomrule", r"\end{longtable}"])

    if tasks:
        window = max(1, window)
        task_groups = [
            tasks[index:index + TASK_ROWS_PER_PAGE]
            for index in range(0, len(tasks), TASK_ROWS_PER_PAGE)
        ]
        for window_start in range(0, max(duration, 1), window):
            window_end = min(window_start + window, duration)
            if window_end <= window_start:
                continue
            for group_index, task_group in enumerate(task_groups):
                group_label = None
                if len(task_groups) > 1:
                    first_row = group_index * TASK_ROWS_PER_PAGE + 1
                    last_row = first_row + len(task_group) - 1
                    group_label = f"{first_row}--{last_row}"
                latex.append(chart_tex(
                    data, window_start, window_end, task_group, group_label
                ))

    latex.extend([
        r"\clearpage",
        r"\section*{Job deadline details}",
        r"\begin{longtable}{@{}p{0.19\textwidth}rrrrrp{0.22\textwidth}@{}}",
        r"\toprule",
        r"Task & Release & Deadline & Completion & Response & Exec. budget & Outcome \\",
        r"\midrule",
        r"\endfirsthead",
        r"\toprule",
        r"Task & Release & Deadline & Completion & Response & Exec. budget & Outcome \\",
        r"\midrule",
        r"\endhead",
    ])
    for job in jobs:
        completion = (
            str(job["completion"]) if job["completion"] is not None else "--"
        )
        response = (
            str(job["completion"] - job["release"])
            if job["completion"] is not None else "--"
        )
        status = job_status(job, duration)
        latex.append(
            f"{latex_escape(job['task'])} & {job['release']} & "
            f"{job['deadline']} & {completion} & {response} & "
            f"{job['execution_time']} & "
            f"{latex_escape(status)} \\\\"
        )
    latex.extend([
        r"\bottomrule",
        r"\end{longtable}",
        r"\section*{Model limitations}",
        r"This report models a deterministic, single-processor periodic workload. "
        r"It does not include measured WCET, Linux dispatch latency, interrupts, "
        r"blocking, release jitter, resource contention, or kernel behavior. "
        r"Use it to compare policies and identify modeled deadline misses; "
        r"validate decisions on the target hardware with measured runs before "
        r"treating them as deployment evidence.",
        r"\end{document}",
    ])
    return "\n".join(latex) + "\n"


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--experimenter", required=True, type=Path)
    parser.add_argument("--scenario", required=True, type=Path)
    parser.add_argument("--policy", required=True, choices=("rm", "edf"))
    parser.add_argument("--output", required=True, type=Path)
    parser.add_argument("--window", type=int, default=CHART_WINDOW_DEFAULT)
    args = parser.parse_args()

    pdflatex = shutil.which("pdflatex")
    if pdflatex is None:
        parser.error("pdflatex was not found; install TeX Live with TikZ support")
    if args.window <= 0:
        parser.error("--window must be greater than zero")

    command = [
        str(args.experimenter.resolve()),
        str(args.scenario),
        args.policy,
        "--json",
    ]
    simulation = subprocess.run(command, capture_output=True, text=True)
    if simulation.returncode != 0:
        sys.stderr.write(simulation.stderr)
        raise SystemExit(simulation.returncode)

    try:
        data = json.loads(simulation.stdout)
    except json.JSONDecodeError as error:
        raise SystemExit(f"Experimenter returned invalid JSON: {error}") from error

    args.output.parent.mkdir(parents=True, exist_ok=True)
    document = create_latex(data, args.scenario, args.window)

    with tempfile.TemporaryDirectory(prefix="simulation-pdf-") as temporary:
        temporary_path = Path(temporary)
        tex_file = temporary_path / "simulation-report.tex"
        tex_file.write_text(document, encoding="utf-8")
        compilation = subprocess.run(
            [
                pdflatex,
                "-interaction=nonstopmode",
                "-halt-on-error",
                "-output-directory",
                str(temporary_path),
                str(tex_file),
            ],
            capture_output=True,
            text=True,
        )
        if compilation.returncode != 0:
            details = "\n".join(compilation.stdout.splitlines()[-25:])
            raise SystemExit(f"PDF compilation failed:\n{details}")

        generated_pdf = temporary_path / "simulation-report.pdf"
        if not generated_pdf.is_file():
            raise SystemExit("pdflatex completed without producing the expected PDF")
        shutil.copyfile(generated_pdf, args.output)

    print(f"PDF report written to {args.output}")


if __name__ == "__main__":
    main()
