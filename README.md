# SLM OpenMP Graph Algorithm Benchmark

A production-quality framework for evaluating Small Language Models (SLMs) on parallel graph algorithm code generation using OpenMP. Designed for reproducibility, resumability, and extensibility on HPC clusters with SLURM.

## Overview

This framework evaluates **6 language models** across **3 graph problems** and **3 prompt difficulty levels**, measuring their ability to generate correct, parallel C++ code.

### Models

| Model | HuggingFace ID | Type |
|-------|---------------|------|
| HPC-Coder-v2-1.3B | `hpcgroup/hpc-coder-v2-1.3b` | Instruct (custom) |
| MonoCoder-OMP | `MonoCoder/MonoCoder_OMP` | Completion |
| Qwen2.5-Coder-1.5B | `Qwen/Qwen2.5-Coder-1.5B` | Completion |
| DeepSeek-Coder-1.3B | `deepseek-ai/deepseek-coder-1.3b-instruct` | Instruct (chat) |
| Qwen2.5-1.5B-Instruct | `Qwen/Qwen2.5-1.5B-Instruct` | Instruct (chat) |
| Llama-3.2-3B-Instruct | `meta-llama/Llama-3.2-3B-Instruct` | Instruct (chat) |

### Problems

| Problem | Graph Format | Algorithm |
|---------|-------------|-----------|
| BFS | CSR | Frontier-based parallel BFS |
| SSSP | Edge List | Parallel Bellman-Ford |
| Triangle Counting | CSR (sorted) | Sorted-list intersection |

### Prompt Levels

| Level | Description |
|-------|------------|
| L1 (Short) | Algorithm name + function signature |
| L2 (Medium) | Algorithm explanation + concurrency guidance |
| L3 (Long) | Full pseudocode |

## Directory Structure

```
.
├── configs/
│   ├── models.yaml              # Model configurations
│   └── benchmark.yaml           # Benchmark parameters
├── prompts/
│   ├── bfs/                     # L1, L2, L3 prompts for BFS
│   ├── sssp/                    # L1, L2, L3 prompts for SSSP
│   └── triangle_counting/       # L1, L2, L3 prompts for Triangle Counting
├── references/
│   ├── bfs/baseline.cpp         # Verified BFS baseline
│   ├── sssp/baseline.cpp        # Verified SSSP baseline
│   └── triangle_counting/baseline.cpp
├── drivers/
│   ├── bfs_driver.cpp           # I/O harness for BFS
│   ├── sssp_driver.cpp          # I/O harness for SSSP
│   └── triangle_counting_driver.cpp
├── datasets/                    # Generated test graphs & expected outputs
├── generated/                   # Model outputs (created at runtime)
│   └── <model>/<problem>/<level>/run_<N>/
│       ├── prompt.txt
│       ├── response.txt
│       ├── code.cpp
│       ├── assembled.cpp
│       ├── compile.log
│       ├── run.log
│       └── metadata.json
├── results/                     # Aggregated results
├── scripts/
│   ├── generate_graphs.py       # Test graph generator
│   ├── generate_reference_outputs.sh
│   ├── generate.py              # Code generation from models
│   ├── compile.py               # Compilation
│   ├── execute.py               # Execution & evaluation
│   ├── benchmark.py             # End-to-end orchestrator
│   └── summarize.py             # Result aggregation
├── slurm/
│   ├── run_benchmark.slurm      # Full benchmark SLURM job
│   ├── run_model.slurm          # Per-model SLURM job
│   └── run_problem.slurm        # Per-problem SLURM job
├── src/
│   ├── models/                  # Model abstraction layer
│   ├── compiler/                # OpenMP compilation
│   ├── executor/                # Binary execution
│   ├── evaluator/               # Correctness evaluation
│   └── utils/                   # I/O, logging, hashing, code extraction
├── requirements.txt
└── README.md
```

## Quick Start

### 1. Installation

```bash
# Clone the repository
git clone <repo-url>
cd slm-par-graph-eval-

# Create virtual environment
python -m venv venv
source venv/bin/activate  # Linux/Mac
# or: venv\Scripts\activate  # Windows

# Install dependencies
pip install -r requirements.txt
```

**Note**: For Llama-3.2 (gated model), authenticate with HuggingFace:
```bash
huggingface-cli login
# or: export HF_TOKEN=your_token
```

### 2. Generate Test Graphs

```bash
python scripts/generate_graphs.py --config configs/benchmark.yaml
```

This creates deterministic test graphs in `datasets/` for all three problems.

### 3. Generate Reference Outputs

```bash
bash scripts/generate_reference_outputs.sh
```

Compiles baseline solutions and generates expected outputs for correctness checking.

### 4. Run the Benchmark

#### Full benchmark (all models × problems × levels):
```bash
python scripts/benchmark.py --config configs/benchmark.yaml --models configs/models.yaml
```

#### Single model:
```bash
python scripts/benchmark.py --model hpc-coder-v2-1.3b
```

#### Single problem:
```bash
python scripts/benchmark.py --problem bfs
```

#### Dry run (list combinations without executing):
```bash
python scripts/benchmark.py --dry-run
```

### 5. View Results

```bash
python scripts/summarize.py
# Results written to:
#   results/benchmark_results.csv
#   results/benchmark_results.json
```

## Running Locally

### On Linux / macOS (Bash)
```bash
python3 -m venv venv
source venv/bin/activate
pip install -r requirements.txt

# Generate graphs & reference outputs
python scripts/generate_graphs.py --config configs/benchmark.yaml
bash scripts/generate_reference_outputs.sh

# Run benchmark (e.g. single model & problem)
python scripts/benchmark.py --model hpc-coder-v2-1.3b --problem bfs
```

### On Windows (PowerShell)
```powershell
python -m venv venv
.\venv\Scripts\Activate.ps1
pip install -r requirements.txt

# Generate graphs & reference outputs
python scripts/generate_graphs.py --config configs/benchmark.yaml
.\scripts\generate_reference_outputs.ps1

# Run benchmark (e.g. single model & problem)
python scripts/benchmark.py --model hpc-coder-v2-1.3b --problem bfs
```

---

## Running on IIIT Ada HPC Cluster (SLURM)

### 1. Upload Project to Ada
Connect to IIIT VPN, then copy the project directory to Ada:

**From Linux:**
```bash
rsync -avz ./ username@ada.iiit.ac.in:~/SLM-GraphBench
```

**From Windows PowerShell:**
```powershell
scp -r C:\path\to\SLM-GraphBench username@ada.iiit.ac.in:~/SLM-GraphBench
```

### 2. Connect & Submit SLURM Benchmark Job
```bash
ssh -X username@ada.iiit.ac.in
cd ~/SLM-GraphBench

# Ensure log directory exists
mkdir -p logs/slurm

# Fix line endings (only if you uploaded from Windows)
sed -i 's/\r$//' slurm/*.slurm scripts/*.sh
```


**Option A: Run specific models in a single job (pass model names as argument)**:
```bash
sbatch --export=ALL,MODELS="deepseek-coder-1.3b-instruct qwen2.5-coder-1.5b qwen2.5-1.5b-instruct" slurm/run_models.slurm
```

**Option B: Run Llama-3.2 (requires HuggingFace token)**:
```bash
# Pass your HF token via sbatch export:
sbatch --export=ALL,HF_TOKEN="hf_your_token_here",MODELS="llama-3.2-3b-instruct" slurm/run_models.slurm
```

**Option C: Run full benchmark across all 6 models**:
```bash
sbatch --export=ALL,HF_TOKEN="hf_your_token_here" slurm/run_benchmark.slurm
```


### 3. Monitor Job Logs

```bash
# Check queue status
squeue -u $USER

# Watch live output (use models_*.out for specific models, or benchmark_*.out for full benchmark)
tail -f logs/slurm/models_*.out
# or: tail -f logs/slurm/benchmark_*.out

# View error logs if needed
cat logs/slurm/*.err
```




## Running Individual Steps

Each step can be run independently:

```bash
# Step 1: Generate code only
python scripts/generate.py --model hpc-coder-v2-1.3b --skip-existing

# Step 2: Compile only (uses existing generated code)
python scripts/compile.py --model hpc-coder-v2-1.3b

# Step 3: Execute and evaluate only
python scripts/execute.py --model hpc-coder-v2-1.3b

# Step 4: Summarize results
python scripts/summarize.py
```

Or skip specific steps in the benchmark runner:

```bash
python scripts/benchmark.py --skip-generate --skip-compile  # Execute only
python scripts/benchmark.py --skip-generate                   # Compile + Execute
```

## Resumability

The framework is fully resumable:

- Each run's `metadata.json` tracks which steps have completed
- `--skip-existing` flag in generation skips runs with existing `code.cpp`
- Compilation skips runs where `compile_success` is already set
- Execution skips runs where `execution_success` is already set
- Re-running `benchmark.py` safely continues from where it left off

## Adding New Models

1. Add an entry to `configs/models.yaml`:
   ```yaml
   - name: "my-new-model"
     type: hf_local
     model_path: "org/model-name"
     model_class: AutoModelForCausalLM
     tokenizer_class: AutoTokenizer
     prompt_format: chat_template  # or: completion, hpc_instruct
     trust_remote_code: false
     torch_dtype: bfloat16
     max_tokens: 2048
     temperature: 0.0
     do_sample: false
     seed: 42
   ```

2. That's it — the benchmark will automatically pick it up.

## Adding New Problems

1. Create prompt files: `prompts/<problem>/l1.txt`, `l2.txt`, `l3.txt`
2. Create a baseline: `references/<problem>/baseline.cpp`
3. Create a driver: `drivers/<problem>_driver.cpp`
4. Add the problem name to `benchmark.yaml` → `problems` list
5. Add graph generation logic in `scripts/generate_graphs.py`

## Adding New Prompt Levels

1. Create prompt files: `prompts/<problem>/<new_level>.txt` for each problem
2. Add the level to `benchmark.yaml` → `prompt_levels` list

## Configuration Reference

### models.yaml

| Field | Description |
|-------|------------|
| `name` | Display name for the model |
| `type` | Model backend (`hf_local`) |
| `model_path` | HuggingFace model ID or local path |
| `model_class` | Model class (`AutoModelForCausalLM`, `GPTNeoXForCausalLM`) |
| `tokenizer_class` | Tokenizer class (`AutoTokenizer`, `GPT2Tokenizer`) |
| `prompt_format` | How to format prompts (`chat_template`, `hpc_instruct`, `completion`) |
| `trust_remote_code` | Allow custom model code from HF |
| `torch_dtype` | Precision (`float32`, `float16`, `bfloat16`) |
| `max_tokens` | Maximum tokens to generate |
| `temperature` | Sampling temperature (0.0 for greedy) |
| `do_sample` | Whether to use sampling |
| `seed` | Random seed for reproducibility |

### benchmark.yaml

| Field | Description |
|-------|------------|
| `problems` | List of problem names |
| `prompt_levels` | List of prompt levels |
| `num_runs` | Number of runs per configuration |
| `compiler` | C++ compiler path |
| `compile_flags` | Compilation flags |
| `execution_timeout` | Max execution time (seconds) |
| `graph_generation.sizes` | Test graph sizes |
| `graph_generation.seed` | Random seed for graph generation |
| `slurm.*` | SLURM job parameters |

## Output Format

### metadata.json (per run)

```json
{
  "model": "hpc-coder-v2-1.3b",
  "problem": "bfs",
  "prompt_level": "l1",
  "run": 1,
  "timestamp": "2026-08-10T12:00:00+00:00",
  "generation_time": 3.45,
  "code_extracted": true,
  "compile_success": true,
  "compile_time": 0.82,
  "execution_success": true,
  "execution_time": 1.23,
  "timed_out": false,
  "output_correct": true,
  "correctness_details": "all 1000 distances match"
}
```

### benchmark_results.csv

| Column | Description |
|--------|------------|
| `model` | Model name |
| `problem` | Problem name |
| `prompt_level` | Prompt level (l1/l2/l3) |
| `run` | Run number |
| `code_extracted` | Whether C++ was extracted |
| `compile_success` | Whether compilation succeeded |
| `execution_success` | Whether execution completed |
| `output_correct` | Whether output matches reference |
| `generation_time` | Code generation time (s) |
| `compile_time` | Compilation time (s) |
| `execution_time` | Execution time (s) |

## License

This project is for research purposes.
