#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
Code generation script — generates C++ code from language models.

Iterates over configured (model, problem, level, run) combinations,
generates code from each model, extracts the C++ function, and saves
all artifacts (prompt, response, extracted code).

Usage:
    python scripts/generate.py --config configs/benchmark.yaml --models configs/models.yaml
    python scripts/generate.py --model hpc-coder-v2-1.3b --problem bfs --level l1
    python scripts/generate.py --skip-existing
"""

import argparse
import json
import logging
import sys
import time
from datetime import datetime, timezone
from pathlib import Path
from typing import Dict, List, Optional

# Add project root to path.
PROJECT_ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(PROJECT_ROOT))

from src.utils.io import load_yaml, load_prompt, save_artifact, save_json, ensure_dir
from src.utils.logging import setup_logging, get_logger
from src.utils.code_extraction import extract_cpp_function
from src.models.factory import create_model

logger = get_logger("benchmark.generate")


def run_generation(
    models_config: dict,
    benchmark_config: dict,
    model_filter: Optional[str] = None,
    problem_filter: Optional[str] = None,
    level_filter: Optional[str] = None,
    skip_existing: bool = False,
) -> None:
    """Run code generation for all configured combinations.

    Args:
        models_config: Parsed models.yaml.
        benchmark_config: Parsed benchmark.yaml.
        model_filter: If set, only run this model.
        problem_filter: If set, only run this problem.
        level_filter: If set, only run this level.
        skip_existing: If True, skip runs that already have code.cpp.
    """
    problems = benchmark_config["problems"]
    levels = benchmark_config["prompt_levels"]
    num_runs = benchmark_config["num_runs"]
    output_dir = Path(benchmark_config.get("output_dir", "generated"))
    prompts_dir = Path(benchmark_config.get("prompts_dir", "prompts"))

    if problem_filter:
        problems = [p for p in problems if p == problem_filter]
    if level_filter:
        levels = [l for l in levels if l == level_filter]

    models_to_run = models_config["models"]
    if model_filter:
        models_to_run = [m for m in models_to_run if m["name"] == model_filter]

    if not models_to_run:
        logger.error("No models match the filter '%s'", model_filter)
        return

    for model_config in models_to_run:
        model_name = model_config["name"]
        logger.info("=" * 60)
        logger.info("Loading model: %s", model_name)
        logger.info("=" * 60)

        model = create_model(model_config)

        try:
            for problem in problems:
                for level in levels:
                    # Load prompt once per (problem, level).
                    prompt = load_prompt(prompts_dir, problem, level)

                    for run in range(1, num_runs + 1):
                        run_dir = output_dir / model_name / problem / level / f"run_{run}"

                        # Check for existing results.
                        metadata_path = run_dir / "metadata.json"
                        if skip_existing and (run_dir / "code.cpp").exists():
                            logger.info(
                                "SKIP (exists): %s/%s/%s/run_%d",
                                model_name, problem, level, run,
                            )
                            continue

                        logger.info(
                            "Generating: %s/%s/%s/run_%d",
                            model_name, problem, level, run,
                        )

                        ensure_dir(run_dir)

                        # Save the prompt.
                        save_artifact(run_dir / "prompt.txt", prompt)

                        # Generate.
                        try:
                            result = model.generate(prompt)
                            response_text = result.response
                            generation_time = result.generation_time
                        except Exception as e:
                            logger.error("Generation failed: %s", e)
                            response_text = f"ERROR: {e}"
                            generation_time = 0.0

                        # Save raw response.
                        save_artifact(run_dir / "response.txt", response_text)

                        # Extract C++ code.
                        extracted_code = extract_cpp_function(response_text)
                        code_extracted = extracted_code is not None

                        if code_extracted:
                            save_artifact(run_dir / "code.cpp", extracted_code)
                        else:
                            logger.warning(
                                "Code extraction FAILED for %s/%s/%s/run_%d",
                                model_name, problem, level, run,
                            )

                        # Save metadata.
                        metadata = {
                            "model": model_name,
                            "problem": problem,
                            "prompt_level": level,
                            "run": run,
                            "timestamp": datetime.now(timezone.utc).isoformat(),
                            "generation_time": generation_time,
                            "code_extracted": code_extracted,
                            "prompt_tokens": getattr(result, "prompt_tokens", None) if 'result' in dir() else None,
                            "output_tokens": getattr(result, "output_tokens", None) if 'result' in dir() else None,
                            # Placeholders for downstream steps.
                            "compile_success": None,
                            "compile_time": None,
                            "execution_success": None,
                            "execution_time": None,
                            "timed_out": None,
                            "output_correct": None,
                            "correctness_details": None,
                        }
                        save_json(metadata_path, metadata)

        finally:
            model.cleanup()

    logger.info("Generation complete.")


def main() -> None:
    parser = argparse.ArgumentParser(description="Generate C++ code from language models.")
    parser.add_argument("--config", default="configs/benchmark.yaml", help="Benchmark config path.")
    parser.add_argument("--models", default="configs/models.yaml", help="Models config path.")
    parser.add_argument("--model", default=None, help="Run only this model (by name).")
    parser.add_argument("--problem", default=None, help="Run only this problem.")
    parser.add_argument("--level", default=None, help="Run only this prompt level.")
    parser.add_argument("--skip-existing", action="store_true", help="Skip completed runs.")
    args = parser.parse_args()

    setup_logging(log_file=Path("logs/generate.log"))

    benchmark_config = load_yaml(Path(args.config))
    models_config = load_yaml(Path(args.models))

    run_generation(
        models_config=models_config,
        benchmark_config=benchmark_config,
        model_filter=args.model,
        problem_filter=args.problem,
        level_filter=args.level,
        skip_existing=args.skip_existing,
    )


if __name__ == "__main__":
    main()
