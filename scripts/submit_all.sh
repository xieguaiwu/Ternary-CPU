#!/usr/bin/env bash
# TritonSim batch submission script
# Runs the full experiment battery on a multi-core server

set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "$0")" && pwd)"
PROJECT_DIR="$(dirname "$SCRIPT_DIR")"
SIM_BIN="${PROJECT_DIR}/build/triton_sim"
OUTPUT_DIR="${PROJECT_DIR}/output"
LOG_DIR="${OUTPUT_DIR}/logs"

# Configuration
ISAS=("rv32i" "t20m" "t27m")
BENCHMARKS=("crc32" "matmult" "nbody" "st" "qsort" "fir16" "aes128" "sha256")
REPETITIONS=30
PARALLEL=${1:-32}  # Default: 32 parallel jobs
WARMUP=100000000
MEASURE=1000000000

mkdir -p "${OUTPUT_DIR}/stats" "${LOG_DIR}"

echo "=== TritonSim Batch Experiment ==="
echo "Simulator: ${SIM_BIN}"
echo "ISAs: ${ISAS[*]}"
echo "Benchmarks: ${BENCHMARKS[*]}"
echo "Repetitions: ${REPETITIONS}"
echo "Parallel: ${PARALLEL}"
echo "Date: $(date)"
echo ""

if [ ! -f "${SIM_BIN}" ]; then
    echo "Error: Simulator not found. Build first:"
    echo "  mkdir build && cd build && cmake .. && make -j"
    exit 1
fi

# Run the experiment runner
cd "${PROJECT_DIR}"
python3 "${SCRIPT_DIR}/run_experiments.py" \
    --sim "${SIM_BIN}" \
    --isas "${ISAS[@]}" \
    --benchmarks "${BENCHMARKS[@]}" \
    --repetitions "${REPETITIONS}" \
    --parallel "${PARALLEL}" \
    --warmup "${WARMUP}" \
    --measure "${MEASURE}" \
    --output "${OUTPUT_DIR}/stats" \
    2>&1 | tee "${LOG_DIR}/experiment_$(date +%Y%m%d_%H%M%S).log"

# Run analysis
echo ""
echo "=== Running Analysis ==="
python3 "${SCRIPT_DIR}/analyze_results.py" \
    --data-dir "${OUTPUT_DIR}/stats" \
    --output "${OUTPUT_DIR}/analysis.json" \
    2>&1 | tee "${LOG_DIR}/analysis_$(date +%Y%m%d_%H%M%S).log"

echo ""
echo "=== Done ==="
echo "Results: ${OUTPUT_DIR}/stats/"
echo "Analysis: ${OUTPUT_DIR}/analysis.json"
echo "Logs: ${LOG_DIR}/"
