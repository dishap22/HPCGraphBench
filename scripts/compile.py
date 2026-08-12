#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
Compilation script — compiles all generated C++ code with OpenMP.

Walks the generated/ directory tree, assembles each function with its
driver harness, and compiles with g++ -O3 -fopenmp -std=c++17.

Usage:
    python scripts/compile.py --config configs/benchmark.yaml
    python scripts/compile.py --model hpc-coder-v2-1.3b
    python scripts/compile.py --problem bfs
"""

import argparse
import sys
from pathlib import Path
from typing import Optional

# Add project root to path.
PROJECT_ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(PROJECT_ROOT))

from src.utils.io import load_yaml, load_json, save_json, ensure_dir
from src.utils.logging import setup_logging, get_logger
from src.compiler.openmp import OpenMPCompiler
from src.compiler.assembler import assemble_source

logger = get_logger("benchmark.compile")


def run_compilation(
    benchmark_config: dict,
    model_filter: Optional[str] = None,
    problem_filter: Optional[str] = None,
) -> None:
    """Compile all generated code in the output directory.

    Args:
        benchmark_config: Parsed benchmark.yaml.
        model_filter: If set, only compile this model's code.
        problem_filter: If set, only compile this problem's code.
    """
    output_dir = Path(benchmark_config.get("output_dir", "generated"))
    drivers_dir = Path(benchmark_config.get("drivers_dir", "drivers"))
    compiler_path = benchmark_config.get("compiler", "g++")
    compile_flags = benchmark_config.get("compile_flags", "-O3 -fopenmp -std=c++17")

    compiler = OpenMPCompiler(compiler=compiler_path, flags=compile_flags)

    if not output_dir.exists():
        logger.error("Output directory not found: %s", output_dir)
        return

    compiled = 0
    skipped = 0
    failed = 0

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

                    code_path = run_dir / "code.cpp"
                    binary_path = run_dir / "binary"
                    metadata_path = run_dir / "metadata.json"

                    if not code_path.exists():
                        logger.debug("No code.cpp in %s, skipping", run_dir)
                        skipped += 1
                        continue

                    # Check if already compiled successfully.
                    if metadata_path.exists():
                        metadata = load_json(metadata_path)
                        if metadata.get("compile_success") is True and binary_path.exists():
                            logger.debug("Already compiled: %s", run_dir)
                            skipped += 1
                            continue

                    logger.info("Compiling: %s", run_dir)

                    # Read the extracted function code.
                    function_code = code_path.read_text(encoding="utf-8")

                    # Assemble function + driver harness.
                    try:
                        assembled = assemble_source(function_code, problem, drivers_dir)
                    except FileNotFoundError as e:
                        logger.error("Assembly failed: %s", e)
                        failed += 1
                        continue

                    # Save assembled source.
                    assembled_path = run_dir / "assembled.cpp"
                    assembled_path.write_text(assembled, encoding="utf-8")

                    # Compile.
                    result = compiler.compile(
                        source_path=assembled_path,
                        output_path=binary_path,
                        log_path=run_dir / "compile.log",
                    )

                    # Update metadata.
                    if metadata_path.exists():
                        metadata = load_json(metadata_path)
                    else:
                        metadata = {}

                    metadata["compile_success"] = result.success
                    metadata["compile_time"] = result.compile_time
                    metadata["compile_return_code"] = result.return_code
                    save_json(metadata_path, metadata)

                    if result.success:
                        compiled += 1
                    else:
                        failed += 1

    logger.info(
        "Compilation complete: %d compiled, %d failed, %d skipped",
        compiled, failed, skipped,
    )


def main() -> None:
    parser = argparse.ArgumentParser(description="Compile generated C++ code.")
    parser.add_argument("--config", default="configs/benchmark.yaml", help="Benchmark config.")
    parser.add_argument("--model", default=None, help="Compile only this model.")
    parser.add_argument("--problem", default=None, help="Compile only this problem.")
    args = parser.parse_args()

    setup_logging(log_file=Path("logs/compile.log"))

    benchmark_config = load_yaml(Path(args.config))
    run_compilation(
        benchmark_config=benchmark_config,
        model_filter=args.model,
        problem_filter=args.problem,
    )


if __name__ == "__main__":
    main()
