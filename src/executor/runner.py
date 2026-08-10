"""
Binary execution runner with timeout and output capture.

Runs compiled benchmark binaries, piping graph input via stdin and
capturing stdout/stderr.  Enforces configurable timeouts to handle
infinite loops or excessively slow generated code.
"""

import logging
import subprocess
import time
from dataclasses import dataclass
from pathlib import Path
from typing import Optional

logger = logging.getLogger("benchmark.executor.runner")


@dataclass
class RunResult:
    """Result of executing a compiled binary.

    Attributes:
        success: True if the process exited with code 0 and did not timeout.
        stdout: Standard output from the binary.
        stderr: Standard error from the binary.
        return_code: Process exit code (-1 if timed out or crashed).
        execution_time: Wall-clock execution time in seconds.
        timed_out: True if the process was killed due to timeout.
    """
    success: bool
    stdout: str
    stderr: str
    return_code: int
    execution_time: float
    timed_out: bool


class BinaryRunner:
    """Executes compiled OpenMP binaries on test graph inputs.

    Usage:
        runner = BinaryRunner(timeout=120)
        result = runner.run(Path("./binary"), Path("input.txt"))
        if result.success:
            print(result.stdout)
    """

    def __init__(self, timeout: int = 120) -> None:
        """Initialize the runner.

        Args:
            timeout: Maximum execution time in seconds.
        """
        self._timeout = timeout

    def run(
        self,
        binary_path: Path,
        input_file: Path,
        log_path: Optional[Path] = None,
        env_vars: Optional[dict] = None,
    ) -> RunResult:
        """Execute a binary with graph input piped to stdin.

        Args:
            binary_path: Path to the compiled executable.
            input_file: Path to the graph input file (piped to stdin).
            log_path: Optional path to save the run log.
            env_vars: Optional environment variables to set (e.g.,
                OMP_NUM_THREADS).

        Returns:
            RunResult with execution outcome and timing.
        """
        binary_path = Path(binary_path)
        input_file = Path(input_file)

        if not binary_path.exists():
            return RunResult(
                success=False,
                stdout="",
                stderr=f"Binary not found: {binary_path}",
                return_code=-1,
                execution_time=0.0,
                timed_out=False,
            )

        if not input_file.exists():
            return RunResult(
                success=False,
                stdout="",
                stderr=f"Input file not found: {input_file}",
                return_code=-1,
                execution_time=0.0,
                timed_out=False,
            )

        # Build environment.
        import os
        env = os.environ.copy()
        if env_vars:
            env.update(env_vars)

        logger.info(
            "Executing: %s < %s (timeout=%ds)",
            binary_path, input_file, self._timeout,
        )

        start_time = time.perf_counter()
        try:
            with open(input_file, "r", encoding="utf-8") as stdin_file:
                proc = subprocess.run(
                    [str(binary_path)],
                    stdin=stdin_file,
                    capture_output=True,
                    text=True,
                    timeout=self._timeout,
                    env=env,
                )
            execution_time = time.perf_counter() - start_time

            result = RunResult(
                success=(proc.returncode == 0),
                stdout=proc.stdout,
                stderr=proc.stderr,
                return_code=proc.returncode,
                execution_time=execution_time,
                timed_out=False,
            )

        except subprocess.TimeoutExpired:
            execution_time = time.perf_counter() - start_time
            logger.warning(
                "Execution timed out after %.1fs: %s",
                execution_time, binary_path,
            )
            result = RunResult(
                success=False,
                stdout="",
                stderr=f"Execution timed out after {self._timeout}s",
                return_code=-1,
                execution_time=execution_time,
                timed_out=True,
            )

        except Exception as e:
            execution_time = time.perf_counter() - start_time
            logger.error("Execution failed: %s", e)
            result = RunResult(
                success=False,
                stdout="",
                stderr=str(e),
                return_code=-1,
                execution_time=execution_time,
                timed_out=False,
            )

        # Write run log.
        if log_path is not None:
            log_path = Path(log_path)
            log_path.parent.mkdir(parents=True, exist_ok=True)
            with open(log_path, "w", encoding="utf-8") as f:
                f.write(f"Binary: {binary_path}\n")
                f.write(f"Input: {input_file}\n")
                f.write(f"Return code: {result.return_code}\n")
                f.write(f"Execution time: {result.execution_time:.3f}s\n")
                f.write(f"Timed out: {result.timed_out}\n")
                f.write(f"\n--- STDOUT ---\n{result.stdout}\n")
                f.write(f"\n--- STDERR ---\n{result.stderr}\n")

        if result.success:
            logger.info("Execution succeeded in %.3fs", result.execution_time)
        else:
            logger.warning(
                "Execution FAILED (rc=%d, timeout=%s)",
                result.return_code, result.timed_out,
            )

        return result
