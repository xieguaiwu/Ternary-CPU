#!/usr/bin/env python3
"""
TritonSim Experiment Runner
Schedules and executes benchmark simulations across ISAs/configs
"""

import subprocess
import json
import os
import sys
import time
import argparse
from concurrent.futures import ProcessPoolExecutor, as_completed
from dataclasses import dataclass, asdict
from typing import List, Optional

@dataclass
class ExperimentConfig:
    """Single experiment configuration"""
    isa: str          # rv32i, t20m, t27m
    benchmark: str    # crc32, matmult, ...
    seed: int = 0
    warmup_insns: int = 100_000_000
    measure_insns: int = 1_000_000_000

@dataclass
class ExperimentResult:
    """Single experiment result"""
    config: ExperimentConfig
    cycles: int = 0
    instructions: int = 0
    cpi: float = 0.0
    success: bool = False
    error: str = ""
    duration_seconds: float = 0.0

def run_single(config: ExperimentConfig, sim_path: str, output_dir: str) -> ExperimentResult:
    """Run a single simulation experiment"""
    result = ExperimentResult(config=config)
    start_time = time.time()

    try:
        # Build benchmark binary path
        bench_path = os.path.join("benchmarks", config.benchmark,
                                   f"{config.benchmark}_{config.isa}.bin")
        if not os.path.exists(bench_path):
            # Try without ISA suffix
            bench_path = os.path.join("benchmarks", config.benchmark,
                                       f"{config.benchmark}.bin")

        cmd = [
            sim_path,
            "--isa", config.isa,
            "--program", bench_path,
            "--warmup", str(config.warmup_insns),
            "--insns", str(config.measure_insns),
        ]

        # Run simulation
        proc = subprocess.run(
            cmd,
            capture_output=True,
            text=True,
            timeout=3600  # 1 hour max per run
        )

        # Parse output for results
        if proc.returncode == 0:
            for line in proc.stdout.split('\n'):
                if line.startswith("Cycles:"):
                    result.cycles = int(line.split(':')[1].strip())
                elif line.startswith("Insns:"):
                    result.instructions = int(line.split(':')[1].strip())
                elif line.startswith("CPI:"):
                    result.cpi = float(line.split(':')[1].strip())

            result.success = result.instructions > 0
        else:
            result.error = proc.stderr[:500]

    except subprocess.TimeoutExpired:
        result.error = "Timed out after 3600s"
    except Exception as e:
        result.error = str(e)

    result.duration_seconds = time.time() - start_time

    # Save result to file
    os.makedirs(output_dir, exist_ok=True)
    result_file = os.path.join(
        output_dir,
        f"{config.isa}_{config.benchmark}_s{config.seed}.json"
    )
    result_dict = asdict(result)
    result_dict['config'] = asdict(result.config)
    with open(result_file, 'w') as f:
        json.dump(result_dict, f, indent=2)

    return result

def run_experiment_battery(args):
    """Run the full experiment battery"""
    sim_path = args.sim or "./build/triton_sim"
    output_dir = args.output or "output/stats"
    n_repetitions = args.repetitions or 30
    max_parallel = args.parallel or os.cpu_count() or 4

    isas = args.isas or ["rv32i", "t20m"]
    benchmarks = args.benchmarks or [
        "crc32", "matmult", "nbody", "st",
        "qsort", "fir16", "aes128", "sha256"
    ]

    if not os.path.exists(sim_path):
        print(f"Error: Simulator not found at {sim_path}")
        print("Build with: mkdir build && cd build && cmake .. && make -j")
        sys.exit(1)

    # Generate all experiment configs
    experiments: List[ExperimentConfig] = []
    for isa in isas:
        for bench in benchmarks:
            for seed in range(n_repetitions):
                experiments.append(ExperimentConfig(
                    isa=isa,
                    benchmark=bench,
                    seed=seed,
                    warmup_insns=args.warmup or 100_000_000,
                    measure_insns=args.measure or 1_000_000_000,
                ))

    total = len(experiments)
    print(f"Running {total} experiments ({len(isas)} ISAs × {len(benchmarks)} benchmarks × {n_repetitions} reps)")
    print(f"Parallelism: {max_parallel}")
    print(f"Output: {output_dir}")
    print(f"Estimated time: ~{total / max_parallel * 1.5 / 3600:.1f} hours\n")

    # Run in parallel
    completed = 0
    failed = 0
    start = time.time()

    with ProcessPoolExecutor(max_workers=max_parallel) as executor:
        futures = {
            executor.submit(run_single, exp, sim_path, output_dir): exp
            for exp in experiments
        }

        for future in as_completed(futures):
            exp = futures[future]
            completed += 1
            try:
                result = future.result()
                if not result.success:
                    failed += 1

                elapsed = time.time() - start
                rate = completed / elapsed if elapsed > 0 else 0
                eta = (total - completed) / rate if rate > 0 else 0

                status = "✓" if result.success else "✗"
                print(f"\r[{status}] {completed}/{total}  "
                      f"{exp.isa}/{exp.benchmark}/s{exp.seed}  "
                      f"CPI={result.cpi:.3f}  "
                      f"ETA={eta/60:.0f}min  "
                      f"fail={failed}", end="")

    elapsed = time.time() - start
    print(f"\n\nDone! {total} experiments in {elapsed/60:.1f} minutes")
    print(f"Failed: {failed}/{total}")

if __name__ == "__main__":
    parser = argparse.ArgumentParser(description="TritonSim Experiment Runner")
    parser.add_argument("--sim", help="Path to triton_sim binary")
    parser.add_argument("--isas", nargs="+", default=None,
                        help="ISAs to test (e.g., rv32i t20m t27m)")
    parser.add_argument("--benchmarks", nargs="+", default=None,
                        help="Benchmarks to run")
    parser.add_argument("--repetitions", "-n", type=int, default=30,
                        help="Number of repetitions per condition")
    parser.add_argument("--parallel", "-j", type=int, default=None,
                        help="Max parallel jobs")
    parser.add_argument("--warmup", type=int, default=100_000_000,
                        help="Warmup instructions")
    parser.add_argument("--measure", type=int, default=1_000_000_000,
                        help="Measurement instructions")
    parser.add_argument("--output", "-o", default="output/stats",
                        help="Output directory")

    args = parser.parse_args()
    run_experiment_battery(args)
