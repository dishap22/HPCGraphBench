#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
Result summarization - aggregates all metadata.json files into CSV and JSON.

Walks the generated/ directory tree, collects metadata from each run, and
produces summary tables for analysis.

Usage:
    python scripts/summarize.py --config configs/benchmark.yaml
"""

import argparse
import csv
import json
import sys
from pathlib import Path
from typing import Any, Dict, List, Optional

# Add project root to path.
PROJECT_ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(PROJECT_ROOT))

from src.utils.io import load_yaml, load_json, ensure_dir
from src.utils.logging import setup_logging, get_logger

logger = get_logger("benchmark.summarize")

# CSV column order.
CSV_COLUMNS = [
    "model",
    "problem",
    "prompt_level",
    "run",
    "code_extracted",
    "compile_success",
    "execution_success",
    "output_correct",
    "generation_time",
    "compile_time",
    "execution_time",
    "timed_out",
    "correctness_details",
    "output_path",
]


def collect_results(output_dir: Path, iterative_only: bool = False) -> List[Dict[str, Any]]:
    """Collect all metadata.json files from the output directory.

    Args:
        output_dir: Root of the generated/ directory tree.
        iterative_only: If True, only include runs with mode=="iterative".

    Returns:
        List of metadata dictionaries, one per run.
    """
    results = []

    if not output_dir.exists():
        logger.warning("Output directory not found: %s", output_dir)
        return results

    for model_dir in sorted(output_dir.iterdir()):
        if not model_dir.is_dir():
            continue

        for problem_dir in sorted(model_dir.iterdir()):
            if not problem_dir.is_dir():
                continue

            for level_dir in sorted(problem_dir.iterdir()):
                if not level_dir.is_dir():
                    continue

                for run_dir in sorted(level_dir.iterdir()):
                    if not run_dir.is_dir():
                        continue

                    metadata_path = run_dir / "metadata.json"
                    if not metadata_path.exists():
                        continue

                    try:
                        metadata = load_json(metadata_path)
                        metadata["output_path"] = str(run_dir)
                        if iterative_only and metadata.get("mode") != "iterative":
                            continue
                        results.append(metadata)
                    except Exception as e:
                        logger.warning(
                            "Failed to read %s: %s", metadata_path, e
                        )

    return results


def write_csv(results: List[Dict[str, Any]], output_path: Path) -> None:
    """Write results to a CSV file.

    Args:
        results: List of metadata dictionaries.
        output_path: Path for the CSV file.
    """
    output_path.parent.mkdir(parents=True, exist_ok=True)

    with open(output_path, "w", newline="", encoding="utf-8") as f:
        writer = csv.DictWriter(f, fieldnames=CSV_COLUMNS, extrasaction="ignore")
        writer.writeheader()
        for row in results:
            writer.writerow(row)

    logger.info("Wrote CSV: %s (%d rows)", output_path, len(results))


def write_json_summary(results: List[Dict[str, Any]], output_path: Path) -> None:
    """Write results to a JSON file.

    Args:
        results: List of metadata dictionaries.
        output_path: Path for the JSON file.
    """
    output_path.parent.mkdir(parents=True, exist_ok=True)

    with open(output_path, "w", encoding="utf-8") as f:
        json.dump(results, f, indent=2, default=str)

    logger.info("Wrote JSON: %s (%d entries)", output_path, len(results))


def print_summary_table(results: List[Dict[str, Any]]) -> None:
    """Print a summary table to the console.

    Args:
        results: List of metadata dictionaries.
    """
    if not results:
        logger.info("No results to summarize.")
        return

    # Aggregate by model.
    model_stats: Dict[str, Dict[str, int]] = {}
    for r in results:
        model = r.get("model", "unknown")
        if model not in model_stats:
            model_stats[model] = {
                "total": 0, "extracted": 0, "compiled": 0,
                "executed": 0, "correct": 0,
            }
        stats = model_stats[model]
        stats["total"] += 1
        if r.get("code_extracted"):
            stats["extracted"] += 1
        if r.get("compile_success"):
            stats["compiled"] += 1
        if r.get("execution_success"):
            stats["executed"] += 1
        if r.get("output_correct"):
            stats["correct"] += 1

    # Print table.
    print("\n" + "=" * 80)
    print(f"{'Model':<35} {'Total':>6} {'Extract':>8} {'Compile':>8} {'Execute':>8} {'Correct':>8}")
    print("-" * 80)
    for model, stats in sorted(model_stats.items()):
        total = stats["total"]
        print(
            f"{model:<35} {total:>6} "
            f"{stats['extracted']:>6}/{total:<1} "
            f"{stats['compiled']:>6}/{total:<1} "
            f"{stats['executed']:>6}/{total:<1} "
            f"{stats['correct']:>6}/{total:<1}"
        )
    print("=" * 80)

    # Aggregate by problem.
    problem_stats: Dict[str, Dict[str, int]] = {}
    for r in results:
        problem = r.get("problem", "unknown")
        if problem not in problem_stats:
            problem_stats[problem] = {"total": 0, "correct": 0, "compiled": 0}
        problem_stats[problem]["total"] += 1
        if r.get("compile_success"):
            problem_stats[problem]["compiled"] += 1
        if r.get("output_correct"):
            problem_stats[problem]["correct"] += 1

    print(f"\n{'Problem':<25} {'Total':>6} {'Compiled':>9} {'Correct':>8}")
    print("-" * 50)
    for problem, stats in sorted(problem_stats.items()):
        total = stats["total"]
        print(
            f"{problem:<25} {total:>6} "
            f"{stats['compiled']:>7}/{total:<1} "
            f"{stats['correct']:>6}/{total:<1}"
        )
    print("=" * 50 + "\n")


def run_summarize(benchmark_config: dict, iterative_only: bool = False) -> None:
    """Run result summarization.

    Args:
        benchmark_config: Parsed benchmark.yaml.
        iterative_only: If True, only summarize iterative runs (ignore one-shot).
    """
    output_dir = Path(benchmark_config.get("output_dir", "generated"))
    results_dir = Path(benchmark_config.get("results_dir", "results"))

    results = collect_results(output_dir, iterative_only=iterative_only)
    logger.info("Collected %d results from %s", len(results), output_dir)

    if results:
        ensure_dir(results_dir)
        write_csv(results, results_dir / "benchmark_results.csv")
        write_json_summary(results, results_dir / "benchmark_results.json")
        print_summary_table(results)
    else:
        logger.warning("No results found to summarize.")


def main() -> None:
    parser = argparse.ArgumentParser(description="Summarize benchmark results.")
    parser.add_argument("--config", default="configs/benchmark.yaml", help="Benchmark config.")
    parser.add_argument("--iterative", action="store_true", help="Only summarize iterative feedback loops.")
    args = parser.parse_args()

    setup_logging(log_file=Path("logs/summarize.log"))

    benchmark_config = load_yaml(Path(args.config))
    run_summarize(benchmark_config=benchmark_config, iterative_only=args.iterative)


if __name__ == "__main__":
    main()
