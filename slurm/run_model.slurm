#!/bin/bash
# ============================================================================
# SLURM Job: Per-Model Benchmark
# ============================================================================
# Runs the benchmark pipeline for a single model across all problems/levels.
#
# Usage:
#   sbatch --export=MODEL=hpc-coder-v2-1.3b slurm/run_model.slurm
#
# Or submit all models as separate jobs:
#   for model in hpc-coder-v2-1.3b monocoder-omp qwen2.5-coder-1.5b \
#                deepseek-coder-1.3b-instruct qwen2.5-1.5b-instruct \
#                llama-3.2-3b-instruct; do
#       sbatch --export=MODEL=$model slurm/run_model.slurm
#   done
# ============================================================================

#SBATCH --job-name=graph-bench-model
#SBATCH --output=logs/slurm/model_%j_%x.out
#SBATCH --error=logs/slurm/model_%j_%x.err
#SBATCH --partition=cpu
#SBATCH --nodes=1
#SBATCH --ntasks=1
#SBATCH --cpus-per-task=8
#SBATCH --mem=16G
#SBATCH --time=02:00:00
## #SBATCH --account=YOUR_ACCOUNT
## #SBATCH --qos=YOUR_QOS

set -euo pipefail

# Validate MODEL argument.
if [ -z "${MODEL:-}" ]; then
    echo "ERROR: MODEL environment variable not set."
    echo "Usage: sbatch --export=MODEL=<model-name> slurm/run_model.slurm"
    exit 1
fi

echo "============================================"
echo "Job ID:        $SLURM_JOB_ID"
echo "Model:         $MODEL"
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

# ---- Run benchmark for this model ----
python scripts/benchmark.py \
    --config configs/benchmark.yaml \
    --models configs/models.yaml \
    --model "$MODEL"

echo ""
echo "Model benchmark complete for '$MODEL' at $(date)"
