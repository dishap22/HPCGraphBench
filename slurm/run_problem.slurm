#!/bin/bash
# ============================================================================
# SLURM Job: Per-Problem Benchmark
# ============================================================================
# Runs the benchmark pipeline for a single problem across all models/levels.
#
# Usage:
#   sbatch --export=PROBLEM=bfs slurm/run_problem.slurm
#   sbatch --export=PROBLEM=sssp slurm/run_problem.slurm
#   sbatch --export=PROBLEM=triangle_counting slurm/run_problem.slurm
# ============================================================================

#SBATCH --job-name=graph-bench-problem
#SBATCH --output=logs/slurm/problem_%j_%x.out
#SBATCH --error=logs/slurm/problem_%j_%x.err
#SBATCH --partition=cpu
#SBATCH --nodes=1
#SBATCH --ntasks=1
#SBATCH --cpus-per-task=8
#SBATCH --mem=16G
#SBATCH --time=02:00:00
## #SBATCH --account=YOUR_ACCOUNT
## #SBATCH --qos=YOUR_QOS

set -euo pipefail

# Validate PROBLEM argument.
if [ -z "${PROBLEM:-}" ]; then
    echo "ERROR: PROBLEM environment variable not set."
    echo "Usage: sbatch --export=PROBLEM=<problem-name> slurm/run_problem.slurm"
    exit 1
fi

echo "============================================"
echo "Job ID:        $SLURM_JOB_ID"
echo "Problem:       $PROBLEM"
echo "Node:          $(hostname)"
echo "Start Time:    $(date)"
echo "============================================"

# ---- Module Loading ----
module purge
module load u18/gcc/9.4.0
module load u18/python/3.11.2

# ---- Environment Setup ----
VENV_DIR="${VENV_DIR:-venv}"
if [ -d "$VENV_DIR" ]; then
    source "$VENV_DIR/bin/activate"
fi

export OMP_NUM_THREADS="${SLURM_CPUS_PER_TASK:-8}"

mkdir -p logs/slurm

# ---- Run benchmark for this problem ----
python scripts/benchmark.py \
    --config configs/benchmark.yaml \
    --models configs/models.yaml \
    --problem "$PROBLEM"

echo ""
echo "Problem benchmark complete for '$PROBLEM' at $(date)"
