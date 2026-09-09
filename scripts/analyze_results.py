#!/usr/bin/env python3
"""
TritonSim Statistical Analysis Script
Processes experiment output and performs hypothesis tests
"""

import json
import os
import sys
import math
import argparse
import numpy as np
from scipy import stats as sp_stats
from collections import defaultdict
from typing import Dict, List, Tuple

# Try to import scipy, fall back to manual computation
try:
    from scipy import stats
    HAS_SCIPY = True
except ImportError:
    HAS_SCIPY = False
    print("Warning: scipy not available. Install with: pip install scipy numpy")


def load_results(data_dir: str) -> Dict[str, List[dict]]:
    """Load all experiment results from directory"""
    results = defaultdict(list)

    for fname in os.listdir(data_dir):
        if not fname.endswith('.json'):
            continue
        with open(os.path.join(data_dir, fname)) as f:
            data = json.load(f)
        key = f"{data['config']['isa']}_{data['config']['benchmark']}"
        results[key].append(data)

    return dict(results)


def compute_descriptive(values: List[float]) -> dict:
    """Compute descriptive statistics"""
    arr = np.array(values)
    return {
        'n': len(arr),
        'mean': float(np.mean(arr)),
        'std': float(np.std(arr, ddof=1)),
        'median': float(np.median(arr)),
        'q1': float(np.percentile(arr, 25)),
        'q3': float(np.percentile(arr, 75)),
        'min': float(np.min(arr)),
        'max': float(np.max(arr)),
        'cv': float(np.std(arr, ddof=1) / np.mean(arr)) if np.mean(arr) != 0 else 0,
    }


def paired_ttest(bin_values: List[float], ter_values: List[float],
                 alpha: float = 0.0167) -> dict:
    """Paired t-test with effect size"""
    bin_arr = np.array(bin_values)
    ter_arr = np.array(ter_values)
    diffs = bin_arr - ter_arr

    n = len(diffs)
    mean_diff = float(np.mean(diffs))
    sd_diff = float(np.std(diffs, ddof=1))
    se = sd_diff / math.sqrt(n)

    # t-statistic
    t_stat = mean_diff / se if se > 0 else 0

    # Degrees of freedom
    df = n - 1

    # p-value (two-tailed)
    if HAS_SCIPY:
        p_value = 2 * (1 - stats.t.cdf(abs(t_stat), df))
        # Shapiro-Wilk normality test
        shapiro_stat, shapiro_p = stats.shapiro(diffs)
    else:
        p_value = float('nan')
        shapiro_stat = shapiro_p = float('nan')

    # Cohen's d (paired)
    pooled_sd = math.sqrt((np.std(bin_arr, ddof=1)**2 + np.std(ter_arr, ddof=1)**2) / 2)
    cohens_d = mean_diff / pooled_sd if pooled_sd > 0 else 0

    # 95% CI for mean difference
    if HAS_SCIPY:
        ci = stats.t.interval(0.95, df, loc=mean_diff, scale=se)
    else:
        ci = (mean_diff - 1.96 * se, mean_diff + 1.96 * se)

    # Effect size interpretation
    def interpret_d(d):
        ad = abs(d)
        if ad < 0.2: return "negligible"
        if ad < 0.5: return "small"
        if ad < 0.8: return "medium"
        return "large"

    return {
        'n': n,
        'mean_binary': float(np.mean(bin_arr)),
        'mean_ternary': float(np.mean(ter_arr)),
        'mean_diff': mean_diff,
        'sd_diff': sd_diff,
        't_statistic': t_stat,
        'p_value': p_value,
        'significant': p_value < alpha if not math.isnan(p_value) else None,
        'cohens_d': cohens_d,
        'effect_size': interpret_d(cohens_d),
        'ci_95_lower': ci[0],
        'ci_95_upper': ci[1],
        'shapiro_stat': shapiro_stat,
        'shapiro_p': shapiro_p,
        'normal_assumption_ok': shapiro_p > 0.05 if not math.isnan(shapiro_p) else None,
    }


def analyze_experiment(data_dir: str, alpha: float = 0.0167):
    """Full analysis of experiment results"""
    results = load_results(data_dir)

    print(f"{'='*80}")
    print(f"TritonSim Statistical Analysis")
    print(f"Data: {data_dir}")
    print(f"Alpha (Bonferroni corrected): {alpha}")
    print(f"{'='*80}\n")

    # Group by benchmark
    benchmarks = set()
    for key in results:
        _, bench = key.split('_', 1)
        benchmarks.add(bench)

    # Primary endpoints: CPI, power_ratio, code_density
    for benchmark in sorted(benchmarks):
        bin_key = f"rv32i_{benchmark}"
        t20_key = f"t20m_{benchmark}"

        if bin_key not in results or t20_key not in results:
            continue

        bin_data = results[bin_key]
        t20_data = results[t20_key]

        bin_cpi = [d.get('cpi', float('nan')) for d in bin_data]
        t20_cpi = [d.get('cpi', float('nan')) for d in t20_data]

        # Filter valid data
        valid = [(b, t) for b, t in zip(bin_cpi, t20_cpi)
                 if not math.isnan(b) and not math.isnan(t)]
        if len(valid) < 6:
            print(f"[SKIP] {benchmark}: insufficient data ({len(valid)} pairs)")
            continue

        bin_vals, t20_vals = zip(*valid)

        print(f"\n{'─'*80}")
        print(f"Benchmark: {benchmark}")
        print(f"  Valid pairs: {len(valid)}")

        # Descriptive
        bin_desc = compute_descriptive(list(bin_vals))
        t20_desc = compute_descriptive(list(t20_vals))
        print(f"  Binary CPI:  mean={bin_desc['mean']:.4f}  sd={bin_desc['std']:.4f}  cv={bin_desc['cv']:.4f}")
        print(f"  Ternary CPI: mean={t20_desc['mean']:.4f}  sd={t20_desc['std']:.4f}  cv={t20_desc['cv']:.4f}")

        # Paired t-test
        test_result = paired_ttest(list(bin_vals), list(t20_vals), alpha)

        # Effect ratio (binary/ternary)
        ratio = bin_desc['mean'] / t20_desc['mean'] if t20_desc['mean'] != 0 else float('nan')

        print(f"  CPI Ratio (bin/ter): {ratio:.4f}")
        print(f"  Paired t-test: t={test_result['t_statistic']:.4f}  p={test_result['p_value']:.6f}")
        print(f"  Cohen's d: {test_result['cohens_d']:.4f} ({test_result['effect_size']})")
        print(f"  95% CI for mean diff: [{test_result['ci_95_lower']:.4f}, {test_result['ci_95_upper']:.4f}]")
        if test_result['significant'] is not None:
            print(f"  Significant at α={alpha}: {'YES' if test_result['significant'] else 'NO'}")
        if test_result['normal_assumption_ok'] is not None:
            print(f"  Normality (Shapiro-Wilk): {'OK' if test_result['normal_assumption_ok'] else 'VIOLATED'} "
                  f"(p={test_result['shapiro_p']:.4f})")


def main():
    parser = argparse.ArgumentParser(description="TritonSim Analysis")
    parser.add_argument("--data-dir", "-d", default="output/stats",
                        help="Experiment results directory")
    parser.add_argument("--alpha", "-a", type=float, default=0.0167,
                        help="Significance level (Bonferroni corrected)")
    parser.add_argument("--output", "-o", default="output/analysis.json",
                        help="Analysis output JSON")

    args = parser.parse_args()

    if not os.path.isdir(args.data_dir):
        print(f"Error: data directory '{args.data_dir}' not found")
        sys.exit(1)

    analyze_experiment(args.data_dir, args.alpha)


if __name__ == "__main__":
    main()
