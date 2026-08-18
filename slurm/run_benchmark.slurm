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


#SBATCH -A research
#SBATCH --qos=low
#SBATCH --nodes=1
#SBATCH --ntasks=1
#SBATCH --cpus-per-task=8
#SBATCH --gres=gpu:1
#SBATCH --exclude=gnode035
#SBATCH --mem=16G
#SBATCH --time=06:00:00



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
module load u22/python/3.12.4
module load u22/cuda/12.4

# ---- Environment Setup ----
export HF_TOKEN="${HF_TOKEN:-${HUGGING_FACE_HUB_TOKEN:-}}"

# Use Ada's high-capacity local compute node storage (/ssd_scratch or /scratch) to avoid filling /home quota (25 GB limit)
if [ -d "/ssd_scratch" ]; then
    export HF_HOME="/ssd_scratch/$USER/hf_cache"
elif [ -d "/scratch" ]; then
    export HF_HOME="/scratch/$USER/hf_cache"
elif [ -d "/share1/$USER" ]; then
    export HF_HOME="/share1/$USER/hf_cache"
else
    export HF_HOME="${TMPDIR:-/tmp}/${USER}_hf_cache"
fi
mkdir -p "$HF_HOME"
echo "HF_HOME cache path: $HF_HOME"

VENV_DIR="${VENV_DIR:-venv}"
if [ ! -d "$VENV_DIR" ]; then
    echo "Creating virtualenv with Python 3.12..."
    python3 -m venv "$VENV_DIR"
fi


source "$VENV_DIR/bin/activate"
echo "Activated virtualenv: $VENV_DIR ($(python --version))"

# Install requirements if packages are missing
if ! python -c "import yaml, torch, transformers" 2>/dev/null; then
    echo "Installing requirements..."
    pip install --no-cache-dir -r requirements.txt || python -m pip install -r requirements.txt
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
