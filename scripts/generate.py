#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
Code generation script — generates C++ code from language models.

Supports two modes:

1. One-shot (default):
   Iterates over configured (model, problem, level, run) combinations,
   generates code from each model, extracts the C++ function, and saves
   all artifacts (prompt, response, extracted code).

2. Iterative (--iterative flag):
   Runs **only the L2 prompt level** and loops up to MAX_ITERATIONS times.
   After each generation attempt the code is compiled and executed on the
   test graphs.  If either step fails the error is appended to the prompt
   as feedback and the model is asked to fix the code.  The loop breaks
   early as soon as the generated code compiles AND passes all test cases.

Usage:
    # One-shot (original behaviour):
    python scripts/generate.py --config configs/benchmark.yaml --models configs/models.yaml

    # Iterative feedback loop (L2 only):
    python scripts/generate.py --iterative
    python scripts/generate.py --iterative --model hpc-coder-v2-1.3b --problem bfs
    python scripts/generate.py --iterative --skip-existing
"""

import argparse
import json
import logging
import sys
import time
from datetime import datetime, timezone
from pathlib import Path
from typing import Dict, List, Optional, Tuple

# Add project root to path.
PROJECT_ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(PROJECT_ROOT))

from src.utils.io import load_yaml, load_prompt, save_artifact, save_json, ensure_dir
from src.utils.logging import setup_logging, get_logger
from src.utils.code_extraction import extract_cpp_function
from src.models.factory import create_model
from src.compiler.openmp import OpenMPCompiler
from src.compiler.assembler import assemble_source
from src.executor.runner import BinaryRunner
from src.evaluator.comparator import compare_output

logger = get_logger("benchmark.generate")

# ─────────────────────────────────────────────────────────────────────────────
# Constants
# ─────────────────────────────────────────────────────────────────────────────
MAX_ITERATIONS = 10          # Maximum feedback cycles in iterative mode.
ITERATIVE_LEVEL = "l2"       # Only this prompt level is used in iterative mode.
MAX_ERROR_CHARS = 2000       # Truncate long compiler / execution error messages.


# ─────────────────────────────────────────────────────────────────────────────
# Helpers
# ─────────────────────────────────────────────────────────────────────────────

def _build_feedback_prompt(
    original_prompt: str,
    prev_response: str,
    error_msg: str,
    iteration: int,
) -> str:
    """Build an augmented prompt that adds compiler/execution error feedback.

    Args:
        original_prompt: The original L2 task prompt (unchanged).
        prev_response:   The model's response from the previous iteration.
        error_msg:       The compiler stderr or execution error description.
        iteration:       The iteration number that just failed (1-based).

    Returns:
        New prompt string with feedback appended.
    """
    feedback = (
        f"\n\n"
        f"--- Attempt {iteration} Feedback ---\n"
        f"Your previous code produced the following error:\n\n"
        f"{error_msg.strip()}\n\n"
        f"Please fix the code and output ONLY the corrected C++ function, "
        f"enclosed in a single ```cpp ... ``` block."
    )
    return original_prompt + feedback


def _write_iter_cpp(content: str, run_dir: Path, iteration: int) -> Path:
    """Write assembled C++ source for a specific iteration.

    Args:
        content:   The full assembled C++ source string.
        run_dir:   The run output directory.
        iteration: Current iteration number (1-based).

    Returns:
        Path to the written file.
    """
    path = run_dir / f"assembled_iter{iteration}.cpp"
    path.write_text(content, encoding="utf-8")
    return path


def _summarise_eval_failure(
    problem: str,
    graph_sizes: List[int],
    run_dir: Path,
    datasets_dir: Path,
    binary_path: Path,
    runner: BinaryRunner,
    tolerance: float,
    iteration: int,
) -> Tuple[bool, str]:
    """Execute the binary on all test graphs and summarise failures.

    Args:
        problem:      Problem name ('bfs', 'sssp', 'triangle_counting').
        graph_sizes:  List of graph sizes to test against.
        run_dir:      Directory to write per-size run logs.
        datasets_dir: Root directory of dataset files.
        binary_path:  Path to the compiled binary.
        runner:       BinaryRunner instance.
        tolerance:    Floating-point tolerance for SSSP comparisons.
        iteration:    Current iteration (used for log file naming).

    Returns:
        Tuple of (all_passed: bool, feedback_message: str).
        If all_passed is True the feedback_message is a success summary.
        Otherwise it describes the first failure encountered.
    """
    failures: List[str] = []

    for size in graph_sizes:
        graph_file = datasets_dir / problem / f"graph_{size}.txt"
        expected_file = datasets_dir / problem / f"expected_{size}.txt"

        if not graph_file.exists():
            logger.warning("Graph not found, skipping size %d: %s", size, graph_file)
            continue

        run_result = runner.run(
            binary_path=binary_path,
            input_file=graph_file,
            log_path=run_dir / f"run_iter{iteration}_{size}.log",
        )

        # Save output.
        if run_result.stdout:
            save_artifact(run_dir / f"output_iter{iteration}_{size}.txt", run_result.stdout)

        if not run_result.success:
            if run_result.timed_out:
                msg = (
                    f"Graph size {size}: Execution timed out after "
                    f"{runner._timeout}s. Your algorithm is too slow or "
                    f"contains an infinite loop."
                )
            else:
                msg = (
                    f"Graph size {size}: Runtime error (exit code "
                    f"{run_result.return_code}).\n"
                    f"Stderr: {run_result.stderr[:MAX_ERROR_CHARS]}"
                )
            failures.append(msg)
            continue  # Still test other sizes for completeness.

        # Execution succeeded — check correctness.
        if expected_file.exists():
            eval_result = compare_output(
                problem=problem,
                actual_stdout=run_result.stdout,
                expected_file=expected_file,
                tolerance=tolerance,
            )
            if not eval_result.correct:
                failures.append(
                    f"Graph size {size}: Output incorrect. {eval_result.details}"
                )

    if failures:
        return False, "\n".join(failures)
    return True, "All test cases passed."


# ─────────────────────────────────────────────────────────────────────────────
# One-shot generation (original behaviour)
# ─────────────────────────────────────────────────────────────────────────────

def run_generation(
    models_config: dict,
    benchmark_config: dict,
    model_filter: Optional[str] = None,
    problem_filter: Optional[str] = None,
    level_filter: Optional[str] = None,
    skip_existing: bool = False,
) -> None:
    """Run one-shot code generation for all configured combinations.

    Args:
        models_config:   Parsed models.yaml.
        benchmark_config: Parsed benchmark.yaml.
        model_filter:    If set, only run this model.
        problem_filter:  If set, only run this problem.
        level_filter:    If set, only run this level.
        skip_existing:   If True, skip runs that already have code.cpp.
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

        try:
            model = create_model(model_config)
        except Exception as e:
            logger.error("Failed to load model '%s': %s", model_name, e)
            import gc
            import torch
            gc.collect()
            if torch.cuda.is_available():
                torch.cuda.empty_cache()
            continue

        try:
            for problem in problems:
                for level in levels:
                    prompt = load_prompt(prompts_dir, problem, level)

                    for run in range(1, num_runs + 1):
                        run_dir = output_dir / model_name / problem / level / f"run_{run}"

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
                        save_artifact(run_dir / "prompt.txt", prompt)

                        try:
                            result = model.generate(prompt)
                            response_text = result.response
                            generation_time = result.generation_time
                        except Exception as e:
                            logger.error("Generation failed: %s", e)
                            response_text = f"ERROR: {e}"
                            generation_time = 0.0

                        save_artifact(run_dir / "response.txt", response_text)

                        extracted_code = extract_cpp_function(response_text)
                        code_extracted = extracted_code is not None

                        if code_extracted:
                            save_artifact(run_dir / "code.cpp", extracted_code)
                        else:
                            logger.warning(
                                "Code extraction FAILED for %s/%s/%s/run_%d",
                                model_name, problem, level, run,
                            )

                        metadata = {
                            "model": model_name,
                            "problem": problem,
                            "prompt_level": level,
                            "run": run,
                            "timestamp": datetime.now(timezone.utc).isoformat(),
                            "generation_time": generation_time,
                            "code_extracted": code_extracted,
                            "prompt_tokens": getattr(result, "prompt_tokens", None) if "result" in dir() else None,
                            "output_tokens": getattr(result, "output_tokens", None) if "result" in dir() else None,
                            # Placeholders for downstream steps.
                            "compile_success": None,
                            "compile_time": None,
                            "execution_success": None,
                            "execution_time": None,
                            "timed_out": None,
                            "output_correct": None,
                            "correctness_details": None,
                        }
                        save_json(run_dir / "metadata.json", metadata)

        finally:
            model.cleanup()

    logger.info("Generation complete.")


# ─────────────────────────────────────────────────────────────────────────────
# Iterative feedback loop (new behaviour)
# ─────────────────────────────────────────────────────────────────────────────

def run_iterative_generation(
    models_config: dict,
    benchmark_config: dict,
    model_filter: Optional[str] = None,
    problem_filter: Optional[str] = None,
    skip_existing: bool = False,
) -> None:
    """Run the 10-iteration compile+execute feedback loop using L2 prompts only.

    For each (model, problem, run) combination the loop:
        1. Generates code with the current prompt.
        2. Extracts the C++ function.
        3. Assembles the function with its driver harness.
        4. Compiles with g++ -O3 -fopenmp -std=c++17.
        5. If compilation fails → appends the compiler error to the prompt
           and repeats from step 1.
        6. If compilation succeeds → executes the binary on all test graphs
           and evaluates correctness.
        7. If all test cases pass → saves artefacts and breaks.
        8. If any test case fails → appends the execution/correctness error
           to the prompt and repeats from step 1.
        9. Repeats steps 1-8 up to MAX_ITERATIONS (10) times.

    Only the L2 prompt level is used regardless of benchmark_config.

    Args:
        models_config:    Parsed models.yaml.
        benchmark_config: Parsed benchmark.yaml.
        model_filter:     If set, only run this model.
        problem_filter:   If set, only run this problem.
        skip_existing:    If True, skip runs that already have a final code.cpp.
    """
    problems      = benchmark_config["problems"]
    num_runs      = benchmark_config["num_runs"]
    output_dir    = Path(benchmark_config.get("output_dir", "generated"))
    prompts_dir   = Path(benchmark_config.get("prompts_dir", "prompts"))
    drivers_dir   = Path(benchmark_config.get("drivers_dir", "drivers"))
    datasets_dir  = Path(benchmark_config.get("datasets_dir", "datasets"))
    compiler_path = benchmark_config.get("compiler", "g++")
    compile_flags = benchmark_config.get("compile_flags", "-O3 -fopenmp -std=c++17")
    exec_timeout  = benchmark_config.get("execution_timeout", 120)
    tolerance     = benchmark_config.get("evaluation", {}).get("sssp_tolerance", 1e-6)
    graph_sizes   = benchmark_config.get("graph_generation", {}).get("sizes", [1000])
    iter_cfg      = benchmark_config.get("iterative", {})
    max_iters     = int(iter_cfg.get("max_iterations", MAX_ITERATIONS))

    if problem_filter:
        problems = [p for p in problems if p == problem_filter]

    models_to_run = models_config["models"]
    if model_filter:
        models_to_run = [m for m in models_to_run if m["name"] == model_filter]

    if not models_to_run:
        logger.error("No models match the filter '%s'", model_filter)
        return

    compiler = OpenMPCompiler(compiler=compiler_path, flags=compile_flags)
    runner   = BinaryRunner(timeout=exec_timeout)

    for model_config in models_to_run:
        model_name = model_config["name"]
        logger.info("=" * 60)
        logger.info("Loading model (iterative mode): %s", model_name)
        logger.info("=" * 60)

        try:
            model = create_model(model_config)
        except Exception as e:
            logger.error("Failed to load model '%s' (iterative mode): %s", model_name, e)
            import gc
            import torch
            gc.collect()
            if torch.cuda.is_available():
                torch.cuda.empty_cache()
            continue

        try:
            for problem in problems:
                # Load the L2 prompt once per problem.
                original_prompt = load_prompt(prompts_dir, problem, ITERATIVE_LEVEL)

                for run in range(1, num_runs + 1):
                    run_dir = (
                        output_dir / model_name / problem / ITERATIVE_LEVEL / f"run_{run}"
                    )

                    if skip_existing and (run_dir / "code.cpp").exists():
                        logger.info(
                            "SKIP (exists): %s/%s/%s/run_%d",
                            model_name, problem, ITERATIVE_LEVEL, run,
                        )
                        continue

                    logger.info(
                        "Iterative generation: %s/%s/%s/run_%d  (max %d iterations)",
                        model_name, problem, ITERATIVE_LEVEL, run, max_iters,
                    )

                    ensure_dir(run_dir)
                    save_artifact(run_dir / "prompt.txt", original_prompt)

                    # ── Iteration state ────────────────────────────────────
                    current_prompt    = original_prompt
                    last_response     = ""
                    last_code         = None
                    compile_success   = False
                    all_tests_passed  = False
                    total_gen_time    = 0.0
                    total_prompt_tok  = 0
                    total_output_tok  = 0
                    iteration_reached = 0
                    final_compile_result = None
                    final_eval_all    = False
                    final_eval_detail = None

                    for iteration in range(1, max_iters + 1):
                        iteration_reached = iteration
                        logger.info(
                            "  Iteration %d/%d — %s/%s/run_%d",
                            iteration, max_iters, problem, ITERATIVE_LEVEL, run,
                        )

                        # ── 1. Generate ────────────────────────────────────
                        try:
                            gen_result = model.generate(current_prompt)
                            last_response = gen_result.response
                            total_gen_time += gen_result.generation_time
                            total_prompt_tok += getattr(gen_result, "prompt_tokens", 0) or 0
                            total_output_tok += getattr(gen_result, "output_tokens", 0) or 0
                        except Exception as exc:
                            logger.error("Generation failed at iteration %d: %s", iteration, exc)
                            last_response = f"ERROR: {exc}"
                            # Cannot recover; save what we have and break.
                            break

                        save_artifact(
                            run_dir / f"response_iter{iteration}.txt", last_response
                        )

                        # ── 2. Extract C++ function ────────────────────────
                        extracted = extract_cpp_function(last_response)
                        if extracted is None:
                            error_msg = (
                                "Could not extract a valid C++ function from your "
                                "response. Make sure to enclose the complete function "
                                "in a single ```cpp ... ``` code block."
                            )
                            logger.warning(
                                "  Extraction failed (iter %d) — feeding back.", iteration
                            )
                            current_prompt = _build_feedback_prompt(
                                original_prompt, last_response, error_msg, iteration
                            )
                            continue

                        last_code = extracted

                        # ── 3. Assemble ────────────────────────────────────
                        try:
                            assembled = assemble_source(last_code, problem, drivers_dir)
                        except FileNotFoundError as exc:
                            logger.error("Driver missing — unrecoverable: %s", exc)
                            break  # Driver file is missing; cannot recover.

                        iter_cpp_path = _write_iter_cpp(assembled, run_dir, iteration)

                        # ── 4. Compile ─────────────────────────────────────
                        binary_path = run_dir / "binary"
                        compile_result = compiler.compile(
                            source_path=iter_cpp_path,
                            output_path=binary_path,
                            log_path=run_dir / f"compile_iter{iteration}.log",
                        )
                        final_compile_result = compile_result

                        if not compile_result.success:
                            error_msg = (
                                f"Compilation failed (exit code {compile_result.return_code}):\n"
                                f"{compile_result.stderr[:MAX_ERROR_CHARS]}"
                            )
                            logger.warning(
                                "  Compile failed (iter %d) — feeding back.", iteration
                            )
                            current_prompt = _build_feedback_prompt(
                                original_prompt, last_response, error_msg, iteration
                            )
                            continue

                        compile_success = True

                        # ── 5. Execute + Evaluate ──────────────────────────
                        all_passed, eval_summary = _summarise_eval_failure(
                            problem=problem,
                            graph_sizes=graph_sizes,
                            run_dir=run_dir,
                            datasets_dir=datasets_dir,
                            binary_path=binary_path,
                            runner=runner,
                            tolerance=tolerance,
                            iteration=iteration,
                        )
                        final_eval_all    = all_passed
                        final_eval_detail = eval_summary

                        if all_passed:
                            logger.info(
                                "  SUCCESS at iteration %d — all tests passed.", iteration
                            )
                            all_tests_passed = True
                            break
                        else:
                            error_msg = (
                                f"Your code compiled successfully but failed on the "
                                f"test graphs:\n{eval_summary}"
                            )
                            logger.warning(
                                "  Tests failed (iter %d) — feeding back.", iteration
                            )
                            current_prompt = _build_feedback_prompt(
                                original_prompt, last_response, error_msg, iteration
                            )

                    # ── End of iteration loop ──────────────────────────────

                    # Save the final response and extracted function.
                    save_artifact(run_dir / "response.txt", last_response)
                    if last_code is not None:
                        save_artifact(run_dir / "code.cpp", last_code)
                    else:
                        logger.warning(
                            "No code extracted after %d iterations for "
                            "%s/%s/run_%d",
                            iteration_reached, problem, ITERATIVE_LEVEL, run,
                        )

                    # Build metadata.
                    metadata = {
                        "model":          model_name,
                        "problem":        problem,
                        "prompt_level":   ITERATIVE_LEVEL,
                        "run":            run,
                        "timestamp":      datetime.now(timezone.utc).isoformat(),
                        # Iteration tracking.
                        "mode":                       "iterative",
                        "max_iterations":             max_iters,
                        "iterations_used":            iteration_reached,
                        "compile_success_iteration":  iteration_reached if all_tests_passed else None,
                        # Timing & tokens (accumulated across all iterations).
                        "total_generation_time":  total_gen_time,
                        "total_prompt_tokens":    total_prompt_tok,
                        "total_output_tokens":    total_output_tok,
                        # Code extraction.
                        "code_extracted": last_code is not None,
                        # Compile.
                        "compile_success": compile_success,
                        "compile_time": final_compile_result.compile_time if final_compile_result else None,
                        "compile_return_code": final_compile_result.return_code if final_compile_result else None,
                        # Execution / correctness.
                        "execution_success":    all_tests_passed or (compile_success and final_eval_detail is not None),
                        "output_correct":       final_eval_all,
                        "correctness_details":  final_eval_detail,
                        "timed_out":            None,  # captured per-size in run logs
                    }
                    save_json(run_dir / "metadata.json", metadata)

                    status = "PASSED" if all_tests_passed else ("COMPILE_FAIL" if not compile_success else "TEST_FAIL")
                    logger.info(
                        "Run %d/%d complete — status=%s  iterations=%d/%d",
                        run, num_runs, status, iteration_reached, max_iters,
                    )

        finally:
            model.cleanup()

    logger.info("Iterative generation complete.")


# ─────────────────────────────────────────────────────────────────────────────
# CLI
# ─────────────────────────────────────────────────────────────────────────────

def main() -> None:
    parser = argparse.ArgumentParser(
        description="Generate C++ code from language models (one-shot or iterative)."
    )
    parser.add_argument("--config",  default="configs/benchmark.yaml", help="Benchmark config path.")
    parser.add_argument("--models",  default="configs/models.yaml",    help="Models config path.")
    parser.add_argument("--model",   default=None, help="Run only this model (by name).")
    parser.add_argument("--problem", default=None, help="Run only this problem.")
    parser.add_argument("--level",   default=None, help="Run only this prompt level (one-shot mode only).")
    parser.add_argument("--skip-existing", action="store_true", help="Skip completed runs.")
    parser.add_argument(
        "--iterative", action="store_true",
        help=(
            "Enable 10-iteration compile+execute feedback loop. "
            "Forces L2 prompt level only."
        ),
    )
    args = parser.parse_args()

    setup_logging(log_file=Path("logs/generate.log"))

    benchmark_config = load_yaml(Path(args.config))
    models_config    = load_yaml(Path(args.models))

    if args.iterative:
        if args.level and args.level != ITERATIVE_LEVEL:
            logger.warning(
                "--level '%s' is ignored in iterative mode; using '%s' only.",
                args.level, ITERATIVE_LEVEL,
            )
        run_iterative_generation(
            models_config=models_config,
            benchmark_config=benchmark_config,
            model_filter=args.model,
            problem_filter=args.problem,
            skip_existing=args.skip_existing,
        )
    else:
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
