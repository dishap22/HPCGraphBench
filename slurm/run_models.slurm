#!/bin/bash
# ============================================================================
# SLURM Job: Custom Model Benchmark Runner
# ============================================================================
# Runs the benchmark pipeline for one or more requested models in a single job.
#
# Usage examples:
#   1. Single model:
#      export MODELS="deepseek-coder-1.3b-instruct"
#      sbatch --export=ALL slurm/run_models.slurm
#
#   2. Multiple models:
#      export MODELS="qwen2.5-coder-1.5b-instruct qwen2.5-1.5b-instruct"
#      sbatch --export=ALL slurm/run_models.slurm
# ============================================================================


#SBATCH --job-name=graph-bench-models
#SBATCH --output=logs/slurm/models_%j.out
#SBATCH --error=logs/slurm/models_%j.err
#SBATCH -A research
#SBATCH --qos=low
#SBATCH --nodes=1
#SBATCH --ntasks=1
#SBATCH --cpus-per-task=8
#SBATCH --gres=gpu:1
#SBATCH --exclude=gnode035
#SBATCH --mem=24G
#SBATCH --time=04:00:00


set -euo pipefail

# Check argument
if [ -z "${MODELS:-}" ]; then
    echo "ERROR: MODELS environment variable is not set."
    echo "Usage: sbatch --export=ALL,MODELS=\"model1 model2 ...\" slurm/run_models.slurm"
    exit 1
fi

# Convert commas to spaces if present
MODELS_LIST=$(echo "$MODELS" | tr ',' ' ')

echo "============================================"
echo "Job ID:        $SLURM_JOB_ID"
echo "Job Name:      $SLURM_JOB_NAME"
echo "Requested:     $MODELS_LIST"
echo "Node:          $(hostname)"
echo "Start Time:    $(date)"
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

# Install missing dependencies inside the virtual environment
if ! python -c "import torch, yaml, transformers, accelerate" 2>/dev/null; then
    echo "=== Installing requirements into virtual environment ==="
    python -m pip install --upgrade pip
    python -m pip install -r requirements.txt
fi


export OMP_NUM_THREADS="${SLURM_CPUS_PER_TASK:-8}"
mkdir -p logs/slurm

# ---- Step 0: Ensure graphs & reference outputs exist ----
if [ ! -d "datasets/bfs" ]; then
    echo "=== Generating test graphs ==="
    python scripts/generate_graphs.py --config configs/benchmark.yaml
fi

if [ ! -f "datasets/bfs/expected_1000.txt" ]; then
    echo "=== Generating reference outputs ==="
    bash scripts/generate_reference_outputs.sh
fi

# ---- Run specified models sequentially in this single job ----
for model in $MODELS_LIST; do
    echo ""
    echo "============================================================"
    echo " Running benchmark for model: $model"
    echo "============================================================"
    python scripts/benchmark.py \
        --config configs/benchmark.yaml \
        --models configs/models.yaml \
        --model "$model"
done

echo ""
echo "============================================================"
echo " Summarizing benchmark results..."
echo "============================================================"
python scripts/summarize.py

echo ""
echo "============================================"
echo "Benchmark complete at $(date)"
echo "============================================"
