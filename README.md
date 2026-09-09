# TritonSim v0.3 — Ternary vs Binary CPU Simulation Framework

[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](LICENSE)

**TritonSim** is a cycle-accurate CPU simulation framework for comparing **balanced ternary (base-3)** and **binary (base-2)** processor architectures. It implements three ISAs on a shared microarchitecture to isolate the effect of the numeral system on performance, energy efficiency, and code density.

## Project Status

| Component | Status |
|-----------|--------|
| Core types (TritWord) | ✅ Complete |
| Ternary ALU (with 5-trit LUTs) | ✅ Complete |
| ISA Decoders (RV32I, T20M, T27M) | ✅ Complete |
| Memory Bridge (5-trit↔1-byte) | ✅ Complete |
| Build System (CMake) | ✅ Complete |
| Power Model (Python) | ✅ Complete |
| Experiment Runner | ✅ Complete |
| Statistical Analysis | ✅ Complete |
| Benchmarks (CRC32, matmult, FIR) | ✅ Partial (3/8 ready) |
| gem5 Integration Layer | ⚠️ In progress |
| Full 5-stage Pipeline | ⚠️ In progress |
| T20M/T27M Benchmark Ports | ⚠️ In progress |

## Architecture

```
┌─────────────────────────────────────────────────────┐
│               Benchmark Programs                      │
│  (C → RV32I ASM)  (C → T20M ASM)  (C → T27M ASM)   │
├─────────────────────────────────────────────────────┤
│               TritonSim Simulation Engine             │
│  ┌─────────────────────────────────────────────────┐ │
│  │     Shared Microarchitecture                     │ │
│  │  5-stage pipeline | GShare BP | L1/L2 Cache     │ │
│  ├──────────┬───────────┬──────────────────────────┤ │
│  │ RV32I    │ T20M      │ T27M                     │ │
│  │ Decoder  │ Decoder   │ Decoder                  │ │
│  │ Binary   │ Ternary   │ Ternary                  │ │
│  │ ALU      │ ALU (5t   │ ALU (5t                  │ │
│  │          │  LUT)     │  LUT)                    │ │
│  └──────────┴───────────┴──────────────────────────┘ │
├─────────────────────────────────────────────────────┤
│              Energy Model (Python)                   │
│  Gate-level α/β factors + Interconnect + T-SRAM     │
└─────────────────────────────────────────────────────┘
```

## ISAs

| ISA | Width | Registers | Instruction | Info Capacity | Target |
|:----|:-----:|:---------:|:-----------:|:-------------:|:-------|
| **RV32I** | 32 bit | 32 × 32-bit | 32-bit (4B) | 2³² ≈ 4.3×10⁹ | Binary baseline |
| **T20M** | 20 trit | 32 × 20-trit | 15-trit (3B) | 3²⁰ ≈ 3.5×10⁹ | Information-equivalent |
| **T27M** | 27 trit | 32 × 27-trit | 18-trit (4B) | 3²⁷ ≈ 7.6×10¹² | Extended precision |

## Build

```bash
# Prerequisites
sudo apt install build-essential cmake python3-pip
pip install numpy scipy

# Build
mkdir build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
make -j$(nproc)

# Run
./triton_sim --isa rv32i --program ../benchmarks/crc32/crc32_rv32i.bin
```

## Run Experiments

```bash
# Full experiment battery
bash scripts/submit_all.sh

# Or run specific experiments
python3 scripts/run_experiments.py \
    --isas rv32i t20m \
    --benchmarks crc32 matmult \
    --repetitions 30 \
    --parallel 32

# Analyze results
python3 scripts/analyze_results.py --data-dir output/stats
```

## Power Model

```bash
python3 power_model/analyze.py
```

Performs analytical energy estimation with configurable α (gate count ratio) and β (energy ratio) factors for sensitivity analysis.

## Publications & References

See [references.md](./references.md) for the full bibliography.

## License

MIT
