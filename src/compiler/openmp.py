"""
OpenMP C++ compiler wrapper.

Compiles assembled C++ source files with g++ and OpenMP flags, captures
all compiler output, and reports success/failure with timing.
"""

import logging
import shlex
import subprocess
import time
from dataclasses import dataclass, field
from pathlib import Path
from typing import Optional

logger = logging.getLogger("benchmark.compiler.openmp")


@dataclass
class CompileResult:
    """Result of a compilation attempt.

    Attributes:
        success: True if the compiler returned exit code 0.
        stdout: Compiler's standard output.
        stderr: Compiler's standard error (warnings, errors).
        return_code: Compiler's exit code.
        compile_time: Wall-clock compilation time in seconds.
        command: The full compiler command that was executed.
    """
    success: bool
    stdout: str
    stderr: str
    return_code: int
    compile_time: float
    command: str = ""


class OpenMPCompiler:
    """Wraps g++ compilation with OpenMP support.

    Default flags: -O3 -fopenmp -std=c++17

    Usage:
        compiler = OpenMPCompiler()
        result = compiler.compile(Path("code.cpp"), Path("code"))
        if result.success:
            print("Compilation successful!")
    """

    def __init__(
        self,
        compiler: str = "g++",
        flags: str = "-O3 -fopenmp -std=c++17",
    ) -> None:
        """Initialize the compiler.

        Args:
            compiler: Path or name of the C++ compiler executable.
            flags: Space-separated compiler flags.
        """
        self._compiler = compiler
        self._flags = flags

    def compile(
        self,
        source_path: Path,
        output_path: Path,
        extra_flags: str = "",
        log_path: Optional[Path] = None,
    ) -> CompileResult:
        """Compile a C++ source file.

        Args:
            source_path: Path to the .cpp source file.
            output_path: Path for the output binary (no extension on Linux).
            extra_flags: Additional compiler flags (appended to defaults).
            log_path: Optional path to write the compile log (stdout + stderr).

        Returns:
            CompileResult with compilation outcome and timing.
        """
        source_path = Path(source_path)
        output_path = Path(output_path)

        if not source_path.exists():
            return CompileResult(
                success=False,
                stdout="",
                stderr=f"Source file not found: {source_path}",
                return_code=-1,
                compile_time=0.0,
            )

        # Ensure output directory exists.
        output_path.parent.mkdir(parents=True, exist_ok=True)

        # Build the command.
        flags = self._flags
        if extra_flags:
            flags = f"{flags} {extra_flags}"

        cmd = f"{self._compiler} {flags} -o {output_path} {source_path}"
        cmd_parts = shlex.split(cmd)

        logger.info("Compiling: %s", cmd)

        start_time = time.perf_counter()
        try:
            proc = subprocess.run(
                cmd_parts,
                capture_output=True,
                text=True,
                timeout=120,  # 2-minute timeout for compilation
            )
            compile_time = time.perf_counter() - start_time

            result = CompileResult(
                success=(proc.returncode == 0),
                stdout=proc.stdout,
                stderr=proc.stderr,
                return_code=proc.returncode,
                compile_time=compile_time,
                command=cmd,
            )

        except subprocess.TimeoutExpired:
            compile_time = time.perf_counter() - start_time
            result = CompileResult(
                success=False,
                stdout="",
                stderr="Compilation timed out (>120s)",
                return_code=-1,
                compile_time=compile_time,
                command=cmd,
            )

        except FileNotFoundError:
            result = CompileResult(
                success=False,
                stdout="",
                stderr=f"Compiler not found: {self._compiler}",
                return_code=-1,
                compile_time=0.0,
                command=cmd,
            )

        # Write compile log.
        if log_path is not None:
            log_path = Path(log_path)
            log_path.parent.mkdir(parents=True, exist_ok=True)
            with open(log_path, "w", encoding="utf-8") as f:
                f.write(f"Command: {cmd}\n")
                f.write(f"Return code: {result.return_code}\n")
                f.write(f"Compile time: {result.compile_time:.3f}s\n")
                f.write(f"\n--- STDOUT ---\n{result.stdout}\n")
                f.write(f"\n--- STDERR ---\n{result.stderr}\n")

        if result.success:
            logger.info("Compilation succeeded in %.3fs", result.compile_time)
        else:
            logger.warning(
                "Compilation FAILED (rc=%d): %s",
                result.return_code,
                result.stderr[:200],
            )

        return result
