#!/bin/bash
# ============================================================================
# SLURM Job: Full Benchmark
# ============================================================================
# Runs the complete benchmark pipeline (generate → compile → execute →
# summarize) for all models, problems, and prompt levels.
#
# Usage:
#   sbatch slurm/run_benchmark.slurm
#
# Configurable via environment variables or SBATCH directives below.
# ============================================================================

#SBATCH --job-name=graph-bench-full
#SBATCH --output=logs/slurm/benchmark_%j.out
#SBATCH --error=logs/slurm/benchmark_%j.err
#SBATCH --partition=cpu
#SBATCH --nodes=1
#SBATCH --ntasks=1
#SBATCH --cpus-per-task=8
#SBATCH --mem=16G
#SBATCH --time=04:00:00
## Uncomment and set these if required by your cluster:
## #SBATCH --account=YOUR_ACCOUNT
## #SBATCH --qos=YOUR_QOS

set -euo pipefail

echo "============================================"
echo "Job ID:        $SLURM_JOB_ID"
echo "Job Name:      $SLURM_JOB_NAME"
echo "Node:          $(hostname)"
echo "Start Time:    $(date)"
echo "Working Dir:   $(pwd)"
echo "CPUs:          $SLURM_CPUS_PER_TASK"
echo "============================================"

# ---- Module Loading ----
module purge
module load u18/gcc/9.4.0
module load u18/python/3.11.2

# ---- Environment Setup ----
# Activate virtual environment if it exists.
VENV_DIR="${VENV_DIR:-venv}"
if [ -d "$VENV_DIR" ]; then
    source "$VENV_DIR/bin/activate"
    echo "Activated virtualenv: $VENV_DIR"
fi

# Set OpenMP threads to match SLURM allocation.
export OMP_NUM_THREADS="${SLURM_CPUS_PER_TASK:-8}"
echo "OMP_NUM_THREADS=$OMP_NUM_THREADS"

# ---- Create log directories ----
mkdir -p logs/slurm

# ---- Step 0: Generate test graphs (if not already done) ----
if [ ! -d "datasets/bfs" ]; then
    echo ""
    echo "=== Generating test graphs ==="
    python scripts/generate_graphs.py --config configs/benchmark.yaml
fi

# ---- Step 0.5: Generate reference outputs (if not already done) ----
if [ ! -f "datasets/bfs/expected_1000.txt" ]; then
    echo ""
    echo "=== Generating reference outputs ==="
    bash scripts/generate_reference_outputs.sh
fi

# ---- Step 1-4: Run full benchmark ----
echo ""
echo "=== Running full benchmark ==="
python scripts/benchmark.py \
    --config configs/benchmark.yaml \
    --models configs/models.yaml

echo ""
echo "============================================"
echo "Benchmark complete at $(date)"
echo "Results: results/benchmark_results.csv"
echo "============================================"
