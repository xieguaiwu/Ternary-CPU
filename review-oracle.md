---

# 🏛️ Architecture PC Review — Ternary vs Binary CPU Comparison

**Paper under review**: "Ternary vs Binary CPU: A Cycle-Accurate Simulation Comparison Using TritonSim" (tentative)  
**Reviewer role**: Architecture PC Member  
**Date**: 2026-06-10

---

## Executive Summary

This project has produced a competent simulation infrastructure (2519 lines C++, 7 benchmark encoders, analytical power model, statistical analysis pipeline). However, the **core comparative data does not exist**. All results in `COMPARISON.md` are derived from ISA encoding arithmetic and analytical modeling — not from actual benchmark simulation of ternary ISAs. The paper in its current state would be desk-rejected for lack of empirical evidence.

**Bottom line**: The infrastructure is PhD-thesis ready; the evidence is not even workshop-paper ready. Gap: 3-6 months of focused work.

---

## 🔴 CRITICAL — Missing Without Which the Paper Is Rejected

### C1. No T20M/T27M Benchmark Simulation Results Exist

**What's missing**: All 7 benchmarks (crc32, mat4, fir4, nbody, st, qsort, sha256, aes128) have only RV32I binaries. Zero T20M or T27M benchmark programs exist. The `COMPARISON.md` CPI=1.0 claim for T20M/T27M is theoretical (single-issue in-order pipeline assumption), never measured. The code-density comparison is derived from ISA encoding widths (15-trit=3B vs 32-bit=4B), not from actual program size measurements of equivalent algorithms.

**Why critical**: The paper's central claim — "ternary vs binary comparison" — has no ternary data. Every quantitative result in the paper must come from measurement, not deduction.

**How to obtain** (estimated 4-6 weeks):
1. **Write a T20M/T27M assembler** — The Python benchmark encoders (`build_*.py`) currently output RV32I machine code. Extend each encoder to support `--isa t20m` and `--isa t27m` flags, emitting the ternary instruction encoding defined in the plan (§5.2.1-5.2.2). This requires:
   - T20M instruction encoder (15-trit → 3-byte pack using 5-trit/byte encoding)
   - T27M instruction encoder (18-trit → 4-byte pack)
   - Opcode mapping from mnemonic strings to ternary opcodes
   
2. **Port each benchmark algorithm** — For each of the 7 benchmarks, produce functionally equivalent T20M and T27M assembly, handling:
   - **Limited immediate range**: T20M I-type uses 2-trit ([-4,+4] in signed, or [0,242] unsigned) for immediates. Values >4 require LI (load-immediate) sequences using LUI-like construction.
   - **Restricted destination registers**: T20M R-type rd is 2-trit → only x0-x7 can be targets. Benchmarks must be register-allocated within this constraint (or use MOV to spill).
   - **Missing ADDI**: T20M has no add-immediate instruction. `reg += constant` becomes `LI tmp, constant; ADD reg, reg, tmp`.
   - **Missing INC/DEC**: Opcodes 8,9 are unassigned in the decoder. Either add them or expand to 2-instruction sequences (ADD reg, reg, 1).
   - **Branch offset range**: T20M branch offset is 2-trit = [-4,+4] instructions. Loops spanning >4 instructions need JMP trampolines.

3. **Verify functional equivalence** — Cross-validate all three ISA implementations produce identical outputs for each benchmark.

4. **Run the experiment** — Use the existing `scripts/run_experiments.py` with n=30 repetitions across all 3 ISAs × 7 benchmarks = 630 simulation runs. Expected runtime on 32 cores: ~2-3 hours.

**Concrete deliverable**: A `COMPARISON.md` table with measured (not derived) columns for each benchmark × ISA:
| Benchmark | RV32I Instr | T20M Instr | T27M Instr | RV32I Bytes | T20M Bytes | T27M Bytes | RV32I Cycles | T20M Cycles | T27M Cycles |
|-----------|------------|------------|------------|-------------|------------|------------|--------------|-------------|-------------|

---

### C2. No Statistical Analysis with Measured Data

**What's missing**: The statistical analysis script (`scripts/analyze_results.py`) is fully implemented (paired t-test, Cohen's d, 95% CI, Shapiro-Wilk, Bonferroni correction) but has never been run on real data because no ternary benchmark simulations exist.

**Why critical**: The plan-v03 explicitly promises pre-registered primary endpoints with n=30 and proper multiplicity correction. Without this, the paper cannot make any statistically justified claims. A reviewer will immediately notice: "You claim CPI=1.0 for all three, but report no p-values, no confidence intervals, and no effect sizes."

**How to obtain**: After completing C1, run `scripts/run_experiments.py` then `scripts/analyze_results.py`. The pipeline is already built — it just needs input data.

**Concrete deliverable**: Per-benchmark tables with:
- Mean CPI (binary vs ternary), paired t-test p-value, Cohen's d, 95% CI
- Mean instruction count ratio with effect sizes
- Shapiro-Wilk normality check results
- Bonferroni-adjusted significance flags (α=0.0167 for 3 primary endpoints)

---

### C3. Power Model Not Calibrated / Not Run on Measured Statistics

**What's missing**: The `power_model/analyze.py` analytical model is parameterized but:
1. Uses synthetic stats (`SimStats(cycles=1000000, ...)`), not actual benchmark statistics
2. α and β factors are literature values without verification
3. No comparison against any industry tool (McPAT, PrimeTime)
4. Clock tree power is estimated as 20% of dynamic power — a rule of thumb, not a model

**Why critical**: The energy results in `COMPARISON.md` (RV32I=2685 µW, T20M=3539 µW, T27M=4560 µW) are the product of (synthetic stats) × (unverified α/β) × (20% clock tree rule-of-thumb). A reviewer will note: "These numbers are not measurements; they are parameterized guesses. Report them as sensitivity analysis ranges, not point estimates."

**How to obtain**:
1. **Run power model on actual per-benchmark statistics** — After C1, feed measured ALU operation counts, memory operation counts, and branch statistics into the power model.
2. **Calibrate against McPAT** — Run the RV32I benchmark traces through McPAT (or CACTI for caches) to validate that the analytical model produces consistent results for the binary baseline. If McPAT says RV32I uses 3.2 mW for FIR and the analytical model says 2.7 mW, that's an acceptable calibration.
3. **Report only as sensitivity analysis** — Present EPR as a function of α ∈ [1.0, 3.0] with α_crossover identified, not as a single "T20M = 1.32×" number. The `sensitivity_scan()` method already exists — use it.

**Concrete deliverable**: EPR heatmap plots (α × β → EPR) with crossover contour lines, generated from per-benchmark measured statistics, with McPAT cross-validation for the binary baseline.

---

### C4. ISA Capability Gap Analysis Missing

**What's missing**: The T20M decoder is missing INC (opcode 8) and DEC (opcode 9) — two instructions listed in the plan-v03 as "convenience instructions that RV32I lacks." More critically, T20M has **no ADDI** (add-immediate), **no I-type arithmetic**, and can only target registers x0-x7 in R-type instructions (2-trit rd field). The T20M branch offset is [-4,+4] instructions.

The plan acknowledges these limitations but provides no quantitative analysis of their impact on benchmark instruction counts. For example:
- How many extra instructions does T20M need to load a 32-bit constant? (RV32I: 1 LUI + 1 ADDI = 2. T20M with [-4,+4] immediate: potentially 5-6 instructions using repeated shifts/adds.)
- How much does the x0-x7 destination restriction force register spilling?
- How does the [-4,+4] branch offset affect loop performance?

**Why critical**: The paper claims "information-equivalent ISAs" — but an ISA that can't express common operations in comparable instruction counts is not practically equivalent, regardless of theoretical information capacity. A reviewer will ask: "You compare 20-trit vs 32-bit information capacity, but your 20-trit ISA can't do `x10 += 42` in one instruction while RV32I can. How is this a fair comparison?"

**How to obtain**:
1. **Add INC/DEC to T20M decoder** — Assign opcodes 8 and 9 (currently unassigned). 30 minutes of work.
2. **Systematic operation coverage analysis** — Produce a table showing, for the 20 most common operations in the benchmarks, how many instructions each ISA requires:
   | Operation | RV32I | T20M | T27M | T20M penalty |
   |-----------|-------|------|------|--------------|
   | `r += imm12` | ADDI (1) | LI+ADD (2-6) | ADDI (1) | 1-5 extra |
   | `r += 1` | ADDI (1) | INC (1) or ADD (2) | INC (1) | 0-1 |
   | `branch if equal` | BEQ (1) | BEQ (1) | BEQ (1) | 0 |
   | `call (far)` | JAL (1) | JMP+... (2-3) | JAL (1) | 1-2 |

3. **Report effective instruction counts** — For each benchmark, report two T20M metrics: raw instruction count and "RV32I-equivalent instruction count" (T20M instructions weighted by RV32I equivalents). This addresses the plan's own proposal (§5.2, "有效指令数").

---

### C5. No Cache/Memory Subsystem Simulation

**What's missing**: The plan-v03 specifies L1 I-cache (32KB), L1 D-cache (32KB), L2 cache (256KB), GShare branch predictor, and TLB. The actual simulator (`main.cc`) is a simple single-cycle model: fetch → decode → execute → writeback, with no cache simulation, no branch predictor, no memory hierarchy.

**Why critical**: The energy model includes cache components (`cache_accesses_l1i` etc.) but the simulator produces zero cache statistics. More importantly, **this is where ternary vs binary might actually differ**. If T20M's 3-byte instructions cause different I-cache alignment and miss patterns than RV32I's 4-byte instructions, that's a real architectural difference that could favor or hurt ternary. A paper reporting only CPI=1.0 and saying "no difference" is missing the mechanism where the difference would appear.

**How to obtain**:
1. **Minimum viable cache model** — Add a simple 2-level cache simulator (~200 lines C++) tracking:
   - L1 I-cache: tag array, LRU replacement, hit/miss counter
   - L1 D-cache: same, with write-back dirty tracking
   - Cache access latency: hit = 1 cycle, miss = 10 cycles (L2), L2 miss = 100 cycles (DRAM)
   
2. **Branch predictor** — Simple GShare (global history XOR PC, 4096-entry PHT). Tracks correct/mispredict counts but doesn't need to model speculative execution for the first paper.

3. **Track statistics per benchmark** — Output: I$ misses, D$ misses, branch mispredictions, total stall cycles. Feed into power model.

**Concrete deliverable**: Cache and branch statistics for all 21 benchmark×ISA combinations, showing whether ternary's different instruction footprint affects memory system behavior.

---

## 🟡 STRONGLY RECOMMENDED — Substantially Improves Paper Quality

### R1. No Standard Benchmark Suite Representation

**What's missing**: All 7 benchmarks are custom, small programs (15-200 instructions each). None are from recognized benchmark suites (Embench-IoT, CoreMark, SPEC CPU, MiBench). The plan-v03 explicitly states "采用 Embench-IoT 中的代表性程序" but the actual benchmarks are self-written encoders.

**Why important**: Architecture reviewers expect standard benchmarks. A paper claiming "ternary vs binary CPU comparison" with 7 hand-rolled micro-benchmarks will be criticized for benchmark selection bias. The plan itself identified this as a blocking issue in v01 → v02 revision.

**How to obtain**: Port at minimum 3 Embench-IoT benchmarks:
- **crc32** — Already exists (but custom implementation); replace with Embench's `crc32` workload
- **matmult-int** — Already exists (16×16); align with Embench matrix multiplication
- **nbody** — Already exists; align input sizes with standard N-body benchmarks
- Add 2 new: **aha-mont64** (Montgomery multiplication), **edn** (embedded Dijkstra navigation)

Use Embench's reference inputs and validation outputs. This signals to reviewers that the results are comparable to published work.

---

### R2. No Dynamic Instruction Mix Analysis

**What's missing**: The simulator tracks only total cycles and instructions. There is no per-instruction-type counting (how many ADDs, MULs, branches, loads, stores per benchmark).

**Why important**: The key comparative question — "does ternary reduce the number of instructions, and if so, which types?" — cannot be answered. The plan-v03's §5.2 discussion of "convenience instructions" (ABS, SIGN, INC, DEC) and their impact is theoretical without dynamic counts.

**How to obtain**: Add a simple `std::map<std::string, uint64_t> insn_counts` to the main simulation loop. Print distribution at end. Feed into analysis for per-category CPI and power breakdown.

**Concrete deliverable**: Pie charts showing instruction mix for each benchmark × ISA, highlighting where T20M's convenience instructions reduce count vs where missing ADDI increases count.

---

### R3. No Quantitative Comparison to Prior Work

**What's missing**: The plan-v03 has an excellent Related Work table (§3.1) with 7 prior works. But there is no quantitative comparison. For example:
- ART-9 reports "54% storage reduction" for 9-trit vs 32-bit. How does T20M's code density compare?
- Ternary Ibex reports energy results for MLPerfTiny. How do the power model predictions compare?
- What clock frequency assumptions do prior works use vs this paper?

**Why important**: A contribution paper must demonstrate incremental contribution over prior art. Saying "we did X" without comparing to "they did Y" weakens the claim.

**How to obtain**: Add a comparison table with quantitative columns:
| Work | Code Density | CPI | Energy Model | Benchmarks | This Paper vs |
|------|:------------:|:---:|:------------:|:----------:|:-------------:|
| ART-9 | 54% reduction (9t) | N/A | Gate-level | 4 pgms | T20M: 25-33% reduction on larger benchmarks |
| Ternary Ibex | 16t ISA | N/A | Gate-level | MLPerfTiny | T20M: comparable width, broader benchmark coverage |

---

### R4. Single-Line vs Dual-Line Encoding Analysis Not Grounded

**What's missing**: The `COMPARISON.md` claims "单线编码可使 T20M 互连降低 37.5%." This assumes 1 wire/trit with 3-level signaling. But there's no analysis of:
- SNR requirements for 3-level signaling at realistic process nodes
- Whether existing I/O standards (PAM-3, MIPI M-PHY) support this
- What clock frequency penalty 3-level signaling incurs

**Why important**: The single most exciting finding — "ternary could beat binary if single-line encoding works" — is an unqualified assertion. A reviewer from circuits/VLSI will immediately ask about voltage margins and BER.

**How to obtain**: Add a subsection on signaling feasibility. Reference PAM-3 (used in 200G/400G Ethernet) and MIPI M-PHY (uses 3-level signaling for some modes). Report realistic SNR margins at 28nm, 7nm, and 3nm based on published interconnect models. Frame as "projection assuming technology trend X" rather than "ternary could beat binary."

---

### R5. No Simulation Validation Against Real Hardware

**What's missing**: The RV32I simulator has never been validated against actual RISC-V hardware. If the simulator has bugs (and 9 have already been found), results may be systematically wrong.

**Why important**: Without validation, all results are "simulator says" — not "architecture performs." Spike (the RISC-V golden model) or actual hardware (SiFive HiFive) should match within acceptable tolerance.

**How to obtain**: Run the 7 RV32I benchmarks on Spike or QEMU-user and compare cycle counts. Since this is a simple in-order model, functional correctness (register values match) is the primary validation. Actual hardware comparison is ideal but can be "future work."

---

## 🟢 NICE-TO-HAVE — Strengthens Paper, Can Defer to Future Work

### N1. RTL/FPGA Verification of Ternary ALU

**What's missing**: The ternary ALU exists only as a C++ LUT implementation. There is no Verilog/VHDL RTL, no synthesis results, no FPGA prototype.

**Value**: Would transform the paper from "simulation suggests" to "implementation demonstrates." Even a small RTL block (ternary adder + multiplier) synthesized to a 28nm library would give credible area/power numbers.

**Deferral strategy**: "Future work: RTL implementation and ASIC/FPGA validation."

---

### N2. Multi-Program Workload / OS Overhead Analysis

**What's missing**: All benchmarks are single programs running to completion. No context switching, no TLB pressure, no OS interaction.

**Value**: Real systems run multiple programs. Ternary's different register file size (32×20t vs 32×32b) means different context switch cost. But this is a second-order effect.

**Deferral strategy**: "Future work: multi-program workloads with context switching."

---

### N3. Ternary Compiler Exploration

**What's missing**: All benchmarks are hand-coded assembly. The plan mentions "手工汇编统一编译" as a deliberate choice to eliminate compiler bias. But a paper that never discusses compiler implications is incomplete.

**Value**: Even a discussion section on "what a ternary LLVM backend would look like" — instruction selection challenges, register allocation constraints with x0-x7 targets, immediate materialization strategies — would demonstrate systems thinking.

**Deferral strategy**: "Future work: LLVM backend for T20M ISA."

---

### N4. Area Estimation

**What's missing**: The power model covers energy but not die area. Binary vs ternary area comparison matters for cost.

**Value**: Even a back-of-envelope calculation: "Binary 32-bit ALU ≈ 10K gates. Ternary 20-trit ALU with α=1.6 ≈ 16K gates. T-SRAM at γ=1.8 requires 1.8× area per stored bit-equivalent." Would add a dimension to the comparison.

**Deferral strategy**: Include in the paper as a brief analytical estimate.

---

## Summary Priority Matrix

| ID | Item | Severity | Effort | Dependencies |
|:--:|:-----|:--------:|:------:|:------------|
| C1 | T20M/T27M benchmark ports + simulation | 🔴 | 4-6 weeks | None |
| C2 | Statistical analysis with real data | 🔴 | 2 days | C1 |
| C3 | Power model calibration + per-benchmark | 🔴 | 2 weeks | C1 |
| C4 | ISA capability gap analysis | 🔴 | 1 week | C1 (informs it) |
| C5 | Cache/memory subsystem | 🔴 | 3-4 weeks | None |
| R1 | Standard benchmarks (Embench) | 🟡 | 2-3 weeks | C1 |
| R2 | Dynamic instruction mix | 🟡 | 3 days | C1 |
| R3 | Prior work comparison | 🟡 | 1 week | C1, C3 |
| R4 | Signaling feasibility analysis | 🟡 | 1 week | None |
| R5 | Simulator validation | 🟡 | 1 week | None |
| N1-N4 | RTL/OS/Compiler/Area | 🟢 | Future work | — |

**Critical path**: C5 (cache model, 3-4 weeks) → C1 (benchmark ports, 4-6 weeks, partially parallelizable with C5) → C2+C3+R1 (analysis and calibration, 3 weeks).  
**Minimum viable submission**: ~10-14 weeks of focused work.

---

## Final Verdict

**The research question is important and well-framed.** The simulation infrastructure is solid. The experimental design (plan-v03) is rigorous. The gap is entirely in **execution** — the actual comparative experiment has not been run yet. The current `COMPARISON.md` is a simulation of what the results *might* look like if the experiments were done, not a report of what was measured.

**Recommendation**: Do not submit in current state. Complete C1-C5 before submission. The resulting paper would be appropriate for **ISPASS**, **ICCD**, or **IEEE CAL** (Computer Architecture Letters) — venues that value simulation-based architecture comparison with rigorous methodology.