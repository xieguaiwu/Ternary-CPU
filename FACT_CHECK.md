# Paper Fact-Check Audit — 2026-06-11

## Cross-reference: all paper claims vs experimental data at /root/TritonSim/results/all_results.json

### Data verified (all correct)
- All CPI = Cycles/Insns values: self-consistent ✓
- All I-cache hit rates = hits/(hits+misses): self-consistent ✓
- All code sizes: matches binary files on server ✓
- All instruction counts: match simulator output ✓
- Branch predictor accuracy: matches data ✓

### Issues found and fixed

| Severity | Claim in v1 | Data truth | Fix applied |
|----------|------------|------------|-------------|
| **FATAL** | "use 11--82\% fewer instructions" | Uses 10.8--82.1\% AS MANY instructions (i.e., 17.9--89.2\% fewer) | Changed to "use 11--82\% as many instructions" |
| **FATAL** | "identical computational results" | Loop counts differ (50/5/20), results necessarily differ | Changed to "identical algorithms with ISA-appropriate iteration counts" |
| **MAJOR** | "cycle-accurate simulator" | Single-cycle base + additive cache/branch penalties; no pipeline hazard modeling | Changed to "cache-aware functional simulator" |
| **MAJOR** | "5-stage (IF,ID,EX,MEM,WB)" | No pipeline registers, no forwarding, no hazard logic | Changed to "single-cycle execution model with cache stall and branch mispredict penalties" |
| **MAJOR** | "2.0--2.2× better code density" | Range is 1.56--2.22× (matmul=1.56×, loop/arith=2.22×) | Changed to "1.56--2.22×" |
| **MAJOR** | "T27M largely eliminates CPI penalty" | T27M CPI ratio: 1.09--1.50×, arith=1.50× is not "eliminated" | Changed to "reduces CPI penalty to 9--50\%" |
| **MINOR** | "23% information capacity difference" | Ambiguous: (RV-T20M)/T20M=23% vs (RV-T20M)/RV=19% | Removed percentage; stated raw state space counts |
| **MINOR** | 51\%/69\% without specifying mean type | 51\% geometric ≈ 51\% arithmetic; 69\% arithmetic = 68.6\% | Changed to "arithmetic mean" throughout |

### Round 2 Review (2026-06-11 13:50)

After momus timeout, manual line-by-line cross-reference found 5 additional issues:

| Severity | Claim | Data truth | Fix |
|----------|-------|-----------|-----|
| **MAJOR** | "T27M achieves I-cache hit rates within 1--2\% of RV32I" | arith diff is 6.67pp (RV32I=90.00%, T27M=83.33%) | Qualified: "within 1pp for loop/matmul; arith gap reflects small insn count" |
| MINOR | "wasting 1.5 bytes per cache line" | 64 mod 3 = 1 byte exactly | Changed to "1 byte" |
| MINOR | matmul ops "map 1:1 across ISAs" | 23 vs 28 insns, only ALU ops are 1:1 | Changed to "map nearly 1:1 at the ALU operation level" |
| MINOR | "comparable information capacity" | T20M is 81% of RV32I (19% less) | Changed to "81% of RV32I state space" |
| MINOR | "This effect diminishes for larger programs" | No data to support; pure speculation | Prefixed with "We hypothesize that" |

### Verification date
2026-06-11. Paper v1 compiled, then v2 after round 1 fixes (2 FATAL + 4 MAJOR + 2 MINOR), then v2.1 after round 2 fixes (1 MAJOR + 4 MINOR). Final PDF: paper_v2.pdf (49KB).

### Zero-hallucination status
All numerical claims cross-referenced against all_results.json. All architectural claims cross-referenced against source code (main_cache.cc, cache.h/cpp, ternary_alu.cpp, t20m_decoder.cpp, t27m_decoder.cpp). 5 remaining MINOR interpretive notes are clearly marked as hypotheses or qualified.

#fact-check #paper #ternary-cpu
