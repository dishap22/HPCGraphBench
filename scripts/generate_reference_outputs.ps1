# PowerShell script to generate reference outputs from baseline solutions on Windows.
# Compiles baseline solutions using g++ (or cl) and runs them on dataset graphs to produce expected output files.

$ErrorActionPreference = "Stop"

$SCRIPT_DIR = Split-Path -Parent $MyInvocation.MyCommand.Definition
$PROJECT_ROOT = Split-Path -Parent $SCRIPT_DIR

$REFERENCES_DIR = Join-Path $PROJECT_ROOT "references"
$DRIVERS_DIR = Join-Path $PROJECT_ROOT "drivers"
$DATASETS_DIR = Join-Path $PROJECT_ROOT "datasets"
$BUILD_DIR = Join-Path $PROJECT_ROOT ".build_reference"

if (-not (Test-Path $BUILD_DIR)) {
    New-Item -ItemType Directory -Path $BUILD_DIR | Out-Null
}

Write-Host "==================================================" -ForegroundColor Cyan
Write-Host " Generating Reference Outputs (PowerShell) " -ForegroundColor Cyan
Write-Host "==================================================" -ForegroundColor Cyan
Write-Host "Project root: $PROJECT_ROOT`n"

# Check compiler availability
$COMPILER = "g++"
if (-not (Get-Command g++ -ErrorAction SilentlyContinue)) {
    Write-Host "[WARNING] 'g++' compiler not found in PATH." -ForegroundColor Yellow
    Write-Host "Attempting to locate MSVC (cl.exe)..." -ForegroundColor Yellow
    
    if (Get-Command cl -ErrorAction SilentlyContinue) {
        Write-Host "[INFO] MSVC 'cl.exe' detected. Using MSVC compiler." -ForegroundColor Green
        $COMPILER = "cl"
    } else {
        Write-Host "`n[ERROR] No C++ compiler found (g++ or cl)." -ForegroundColor Red
        Write-Host "Please install MinGW-w64 / g++ with OpenMP support and add it to your PATH." -ForegroundColor Yellow
        exit 1
    }
}

$PROBLEMS = @(
    @{ Name = "bfs"; Baseline = "bfs\baseline.cpp"; Driver = "bfs_driver.cpp"; Prefix = "bfs" },
    @{ Name = "sssp"; Baseline = "sssp\baseline.cpp"; Driver = "sssp_driver.cpp"; Prefix = "sssp" },
    @{ Name = "triangle_counting"; Baseline = "triangle_counting\baseline.cpp"; Driver = "triangle_counting_driver.cpp"; Prefix = "tc" }
)

foreach ($prob in $PROBLEMS) {
    $pName = $prob.Name
    Write-Host "`n--- Problem: $pName ---" -ForegroundColor Yellow

    $baselinePath = Join-Path $REFERENCES_DIR $prob.Baseline
    $driverPath = Join-Path $DRIVERS_DIR $prob.Driver
    $fullCppPath = Join-Path $BUILD_DIR "$($prob.Prefix)_full.cpp"
    $exePath = Join-Path $BUILD_DIR "$($prob.Prefix)_ref.exe"

    # Concatenate baseline code + driver harness into a single unit
    Get-Content $baselinePath, $driverPath | Set-Content $fullCppPath

    # Compile binary
    if ($COMPILER -eq "g++") {
        & g++ -O3 -fopenmp -std=c++17 -o $exePath $fullCppPath
    } else {
        & cl /O2 /openmp /std:c++17 /Fe:$exePath $fullCppPath
    }

    if ($LASTEXITCODE -ne 0) {
        Write-Host "[ERROR] Failed to compile reference binary for $pName" -ForegroundColor Red
        continue
    }
    Write-Host "  [SUCCESS] Compiled $pName reference executable." -ForegroundColor Green

    # Process all graph dataset files
    $probDataDir = Join-Path $DATASETS_DIR $pName
    $graphFiles = Get-ChildItem -Path $probDataDir -Filter "graph_*.txt" -ErrorAction SilentlyContinue

    if (-not $graphFiles) {
        Write-Host "  [WARNING] No graph files found in $probDataDir." -ForegroundColor Yellow
        Write-Host "            Run: python scripts/generate_graphs.py --config configs/benchmark.yaml" -ForegroundColor Yellow
        continue
    }

    foreach ($gfx in $graphFiles) {
        $size = $gfx.BaseName -replace '^graph_', ''
        $expectedFile = Join-Path $probDataDir "expected_${size}.txt"

        Get-Content $gfx.FullName | & $exePath > $expectedFile
        Write-Host "  [+ Output] Generated expected output: $expectedFile" -ForegroundColor DarkGray
    }
}

Write-Host "`n==================================================" -ForegroundColor Cyan
Write-Host " Reference Output Generation Complete! " -ForegroundColor Cyan
Write-Host "==================================================" -ForegroundColor Cyan
