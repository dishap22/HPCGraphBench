#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
End-to-end benchmark runner.

Orchestrates the full pipeline: generate → compile → execute → summarize.
Supports resumability — checks metadata.json for completed steps and
skips them on re-run.

Usage:
    # One-shot (original):
    python scripts/benchmark.py --config configs/benchmark.yaml --models configs/models.yaml
    python scripts/benchmark.py --model hpc-coder-v2-1.3b
    python scripts/benchmark.py --dry-run

    # Iterative feedback loop (L2 only, compile+execute inlined):
    python scripts/benchmark.py --iterative
    python scripts/benchmark.py --iterative --model hpc-coder-v2-1.3b --problem bfs
"""

import argparse
import sys
from pathlib import Path
from typing import Optional

# Add project root to path.
PROJECT_ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(PROJECT_ROOT))

from src.utils.io import load_yaml
from src.utils.logging import setup_logging, get_logger

logger = get_logger("benchmark")


def run_benchmark(
    benchmark_config: dict,
    models_config: dict,
    model_filter: Optional[str] = None,
    problem_filter: Optional[str] = None,
    level_filter: Optional[str] = None,
    dry_run: bool = False,
    skip_generate: bool = False,
    skip_compile: bool = False,
    skip_execute: bool = False,
    iterative: bool = False,
) -> None:
    """Run the full benchmark pipeline.

    One-shot steps:
        1. Generate code from models (scripts/generate.py logic)
        2. Compile all generated code (scripts/compile.py logic)
        3. Execute and evaluate (scripts/execute.py logic)
        4. Summarize results (scripts/summarize.py logic)

    Iterative steps (when iterative=True):
        1. Generate + compile + execute in a feedback loop (L2 prompts only)
        2. Summarize results

    Args:
        benchmark_config: Parsed benchmark.yaml.
        models_config: Parsed models.yaml.
        model_filter: If set, only process this model.
        problem_filter: If set, only process this problem.
        level_filter: If set, only process this prompt level (one-shot only).
        dry_run: If True, log what would be done without executing.
        skip_generate: Skip the generation step (one-shot only).
        skip_compile: Skip the compilation step (one-shot only).
        skip_execute: Skip the execution step (one-shot only).
        iterative: If True, run the 10-iteration compile+execute feedback loop
                   using L2 prompts only. Overrides skip_compile / skip_execute.
    """
    problems = benchmark_config["problems"]
    levels = benchmark_config["prompt_levels"]
    num_runs = benchmark_config["num_runs"]

    if problem_filter:
        problems = [p for p in problems if p == problem_filter]
    if level_filter:
        levels = [l for l in levels if l == level_filter]

    models = models_config["models"]
    if model_filter:
        models = [m for m in models if m["name"] == model_filter]

    total_combinations = len(models) * len(problems) * len(levels) * num_runs
    logger.info("=" * 60)
    logger.info("BENCHMARK CONFIGURATION")
    logger.info("=" * 60)
    logger.info("  Models:   %d  %s", len(models), [m["name"] for m in models])
    logger.info("  Problems: %d  %s", len(problems), problems)
    logger.info("  Levels:   %d  %s", len(levels), levels)
    logger.info("  Runs:     %d", num_runs)
    logger.info("  Total:    %d combinations", total_combinations)
    logger.info("=" * 60)

    if dry_run:
        logger.info("DRY RUN — listing all combinations:")
        for model_config in models:
            for problem in problems:
                for level in levels:
                    for run in range(1, num_runs + 1):
                        logger.info(
                            "  %s / %s / %s / run_%d",
                            model_config["name"], problem, level, run,
                        )
        logger.info("Total: %d combinations (dry run, nothing executed)", total_combinations)
        return

    # ── Iterative mode ────────────────────────────────────────────────────────
    if iterative:
        logger.info("")
        logger.info("=" * 60)
        logger.info("STEP 1: ITERATIVE CODE GENERATION (L2, compile+execute inlined)")
        logger.info("=" * 60)
        from scripts.generate import run_iterative_generation
        run_iterative_generation(
            models_config=models_config,
            benchmark_config=benchmark_config,
            model_filter=model_filter,
            problem_filter=problem_filter,
            skip_existing=True,
        )
        # Compile and execute are already inlined — jump straight to summarize.
        logger.info("")
        logger.info("=" * 60)
        logger.info("STEP 2: SUMMARIZE RESULTS")
        logger.info("=" * 60)
        from scripts.summarize import run_summarize
        run_summarize(benchmark_config=benchmark_config)

        logger.info("")
        logger.info("=" * 60)
        logger.info("BENCHMARK COMPLETE (iterative mode)")
        logger.info("=" * 60)
        return

    # ── One-shot mode ─────────────────────────────────────────────────────────
    # Step 1: Generation.
    if not skip_generate:
        logger.info("")
        logger.info("=" * 60)
        logger.info("STEP 1: CODE GENERATION")
        logger.info("=" * 60)
        from scripts.generate import run_generation
        run_generation(
            models_config=models_config,
            benchmark_config=benchmark_config,
            model_filter=model_filter,
            problem_filter=problem_filter,
            level_filter=level_filter,
            skip_existing=True,
        )
    else:
        logger.info("STEP 1: Skipped (--skip-generate)")

    # Step 2: Compilation.
    if not skip_compile:
        logger.info("")
        logger.info("=" * 60)
        logger.info("STEP 2: COMPILATION")
        logger.info("=" * 60)
        from scripts.compile import run_compilation
        run_compilation(
            benchmark_config=benchmark_config,
            model_filter=model_filter,
            problem_filter=problem_filter,
        )
    else:
        logger.info("STEP 2: Skipped (--skip-compile)")

    # Step 3: Execution & Evaluation.
    if not skip_execute:
        logger.info("")
        logger.info("=" * 60)
        logger.info("STEP 3: EXECUTION & EVALUATION")
        logger.info("=" * 60)
        from scripts.execute import run_execution
        run_execution(
            benchmark_config=benchmark_config,
            model_filter=model_filter,
            problem_filter=problem_filter,
        )
    else:
        logger.info("STEP 3: Skipped (--skip-execute)")

    # Step 4: Summarize.
    logger.info("")
    logger.info("=" * 60)
    logger.info("STEP 4: SUMMARIZE RESULTS")
    logger.info("=" * 60)
    from scripts.summarize import run_summarize
    run_summarize(benchmark_config=benchmark_config)

    logger.info("")
    logger.info("=" * 60)
    logger.info("BENCHMARK COMPLETE")
    logger.info("=" * 60)


def main() -> None:
    parser = argparse.ArgumentParser(description="End-to-end benchmark runner.")
    parser.add_argument("--config", default="configs/benchmark.yaml", help="Benchmark config.")
    parser.add_argument("--models", default="configs/models.yaml", help="Models config.")
    parser.add_argument("--model", default=None, help="Run only this model.")
    parser.add_argument("--problem", default=None, help="Run only this problem.")
    parser.add_argument("--level", default=None, help="Run only this prompt level (one-shot mode only).")
    parser.add_argument("--dry-run", action="store_true", help="List combinations without executing.")
    parser.add_argument("--skip-generate", action="store_true", help="Skip code generation (one-shot mode).")
    parser.add_argument("--skip-compile", action="store_true", help="Skip compilation (one-shot mode).")
    parser.add_argument("--skip-execute", action="store_true", help="Skip execution (one-shot mode).")
    parser.add_argument(
        "--iterative", action="store_true",
        help=(
            "Enable 10-iteration compile+execute feedback loop (L2 prompts only). "
            "Overrides --skip-compile and --skip-execute."
        ),
    )
    args = parser.parse_args()

    setup_logging(log_file=Path("logs/benchmark.log"))

    benchmark_config = load_yaml(Path(args.config))
    models_config = load_yaml(Path(args.models))

    run_benchmark(
        benchmark_config=benchmark_config,
        models_config=models_config,
        model_filter=args.model,
        problem_filter=args.problem,
        level_filter=args.level,
        dry_run=args.dry_run,
        skip_generate=args.skip_generate,
        skip_compile=args.skip_compile,
        skip_execute=args.skip_execute,
        iterative=args.iterative,
    )


if __name__ == "__main__":
    main()
