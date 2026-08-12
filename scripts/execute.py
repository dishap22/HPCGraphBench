#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
Execution script — runs compiled binaries on test graphs and evaluates correctness.

For each successfully compiled run, executes the binary on all test graphs,
captures output, and compares against reference expected outputs.

Usage:
    python scripts/execute.py --config configs/benchmark.yaml
    python scripts/execute.py --model hpc-coder-v2-1.3b
    python scripts/execute.py --problem bfs --graph-size 1000
"""

import argparse
import sys
from pathlib import Path
from typing import Optional

# Add project root to path.
PROJECT_ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(PROJECT_ROOT))

from src.utils.io import load_yaml, load_json, save_json, save_artifact
from src.utils.logging import setup_logging, get_logger
from src.executor.runner import BinaryRunner
from src.evaluator.comparator import compare_output

logger = get_logger("benchmark.execute")


def run_execution(
    benchmark_config: dict,
    model_filter: Optional[str] = None,
    problem_filter: Optional[str] = None,
    graph_size: Optional[int] = None,
) -> None:
    """Execute all compiled binaries and evaluate correctness.

    Args:
        benchmark_config: Parsed benchmark.yaml.
        model_filter: If set, only execute this model.
        problem_filter: If set, only execute this problem.
        graph_size: If set, only run on this graph size.
    """
    output_dir = Path(benchmark_config.get("output_dir", "generated"))
    datasets_dir = Path(benchmark_config.get("datasets_dir", "datasets"))
    timeout = benchmark_config.get("execution_timeout", 120)
    tolerance = benchmark_config.get("evaluation", {}).get("sssp_tolerance", 1e-6)
    graph_sizes = benchmark_config.get("graph_generation", {}).get("sizes", [1000])

    if graph_size:
        graph_sizes = [graph_size]

    runner = BinaryRunner(timeout=timeout)

    if not output_dir.exists():
        logger.error("Output directory not found: %s", output_dir)
        return

    executed = 0
    skipped = 0
    failed = 0
    correct = 0

    # Walk: generated/<model>/<problem>/<level>/run_<N>/
    for model_dir in sorted(output_dir.iterdir()):
        if not model_dir.is_dir():
            continue
        if model_filter and model_dir.name != model_filter:
            continue

        for problem_dir in sorted(model_dir.iterdir()):
            if not problem_dir.is_dir():
                continue
            if problem_filter and problem_dir.name != problem_filter:
                continue

            problem = problem_dir.name

            for level_dir in sorted(problem_dir.iterdir()):
                if not level_dir.is_dir():
                    continue

                for run_dir in sorted(level_dir.iterdir()):
                    if not run_dir.is_dir():
                        continue

                    binary_path = run_dir / "binary"
                    metadata_path = run_dir / "metadata.json"

                    if not binary_path.exists():
                        skipped += 1
                        continue

                    # Check if already executed.
                    if metadata_path.exists():
                        metadata = load_json(metadata_path)
                        if metadata.get("execution_success") is not None:
                            logger.debug("Already executed: %s", run_dir)
                            skipped += 1
                            continue
                    else:
                        metadata = {}

                    # Execute on each graph size.
                    for size in graph_sizes:
                        graph_file = datasets_dir / problem / f"graph_{size}.txt"
                        expected_file = datasets_dir / problem / f"expected_{size}.txt"

                        if not graph_file.exists():
                            logger.warning("Graph not found: %s", graph_file)
                            continue

                        logger.info(
                            "Executing: %s (graph_size=%d)", run_dir, size,
                        )

                        # Run the binary.
                        result = runner.run(
                            binary_path=binary_path,
                            input_file=graph_file,
                            log_path=run_dir / f"run_{size}.log",
                        )

                        executed += 1

                        # Evaluate correctness if execution succeeded.
                        eval_result = None
                        if result.success and expected_file.exists():
                            eval_result = compare_output(
                                problem=problem,
                                actual_stdout=result.stdout,
                                expected_file=expected_file,
                                tolerance=tolerance,
                            )
                            if eval_result.correct:
                                correct += 1

                        # Save actual output.
                        if result.stdout:
                            save_artifact(
                                run_dir / f"output_{size}.txt",
                                result.stdout,
                            )

                        # Update metadata (use the first/smallest graph size as primary).
                        if size == graph_sizes[0]:
                            metadata["execution_success"] = result.success
                            metadata["execution_time"] = result.execution_time
                            metadata["timed_out"] = result.timed_out
                            metadata["graph_file"] = str(graph_file)

                            if eval_result is not None:
                                metadata["output_correct"] = eval_result.correct
                                metadata["correctness_details"] = eval_result.details
                            else:
                                metadata["output_correct"] = None
                                metadata["correctness_details"] = (
                                    "Execution failed" if not result.success
                                    else "No expected output file"
                                )

                        if not result.success:
                            failed += 1

                    save_json(metadata_path, metadata)

    logger.info(
        "Execution complete: %d executed, %d correct, %d failed, %d skipped",
        executed, correct, failed, skipped,
    )


def main() -> None:
    parser = argparse.ArgumentParser(description="Execute compiled binaries and evaluate.")
    parser.add_argument("--config", default="configs/benchmark.yaml", help="Benchmark config.")
    parser.add_argument("--model", default=None, help="Execute only this model.")
    parser.add_argument("--problem", default=None, help="Execute only this problem.")
    parser.add_argument("--graph-size", type=int, default=None, help="Run only this graph size.")
    args = parser.parse_args()

    setup_logging(log_file=Path("logs/execute.log"))

    benchmark_config = load_yaml(Path(args.config))
    run_execution(
        benchmark_config=benchmark_config,
        model_filter=args.model,
        problem_filter=args.problem,
        graph_size=args.graph_size,
    )


if __name__ == "__main__":
    main()
