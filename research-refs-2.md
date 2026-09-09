# Research: Ternary vs Binary CPU Comparison — Supporting Literature

> Compiled 2026-06-10 for the Ternary-CPU experiment.

## Summary

Eight research angles were investigated to support the design of a fair and reproducible ternary-vs-binary CPU comparison experiment. Key findings include: (a) the Setun/Setun-70 specifications are well-documented and an implementation-ready spec exists on GitHub; (b) CNTFET-based ternary gates have mature SPICE-level designs with power/delay figures; (c) at least five open-source ternary CPU simulators exist (Tera, Termite, SBTCVM, Ternuino, setun70-emulator); (d) the POSTECH ART-9 paper provides the most rigorous RISC-V-to-ternary ISA comparison methodology, achieving 54% fewer memory cells vs RV-32I; (e) theoretical radix economy favors base 3 but the original argument was for 1950s vacuum tubes — modern justification depends on device-level energy; (f) no McPAT-equivalent exists for ternary logic — gate-level SPICE analysis is the current standard.

---

## Findings by Topic

### Topic 1: Советский Сетунь — Setun and Setun-70 Architecture

1. **Setun (1958)** — A one-address sequential computer with 24 instructions (3 reserved/unused). Used ferrite core + semiconductor diode logic elements (not vacuum tubes, not transistors — a unique threshold-logic implementation). Memory: 3 pages × 54 words ferrite RAM acting as cache for a main magnetic drum. Contained a fast multiplier allowing parallel-like speed. The balanced ternary representation eliminated the signed/unsigned distinction, halving conditional instruction count. [Source](https://www.computer-museum.ru/english/setun.htm) | [Brusentsov & Alvarez, IFIP AICT 357, 2011](https://dl.ifip.org/db/conf/ifip9/sorucom2006/BrusentsovA06.pdf)

2. **Setun-70 (1970)** — A two-stack stack-machine architecture abandoning the single-address design. Introduced the **tryte** (6 trits ≈ 9.5 bits, range −364 to +364). Arithmetic allowed variable operand length: 1, 2, or 3 trytes (results up to 6 trytes). No fixed word size — programs are sequences of tryte-operations and tryte-addresses in postfix (Polish) notation. Hardware: 3 page registers, 27 pages × 81 syllables = 2,187 syllables total memory. Only 50 units produced (including prototypes); manufacturing stopped in 1965 after political resistance. [Source](https://en.wikipedia.org/wiki/Setun-70) | [Implementation-ready spec (Zaneham)](https://github.com/Zaneham/setun70-emulator/blob/main/setun70_spec.md)

3. **Practical lessons for our experiment**: The Setun experience shows that balanced ternary's main practical advantage was not raw speed but **circuit simplicity** — ternary threshold elements required less equipment and power than binary equivalents for the same computation. The Setun cost ~40% of comparable binary machines. The Setun-70's two-stack architecture is remarkably clean and could serve as a minimalist comparison ISA. The fact that only ~50 were built means we have no large-scale manufacturing data to rely on — our comparison must be analytical.

---

### Topic 2: CNTFET-Based Ternary Logic Gates and Standard Cells

1. **CNTFET key advantage**: Carbon Nanotube FETs allow threshold-voltage control by adjusting nanotube diameter, making them naturally suited for multi-Vt ternary logic. Unlike CMOS, CNTFETs offer equal mobilities for n-type and p-type, simplifying ternary gate design. The 32 nm Stanford VS-CNTFET model (Lee et al., 2015) is the de facto standard for SPICE simulation. [Source](https://www.mdpi.com/2079-9292/11/9/1455) | [Lin, Kim & Lombardi, IEEE TNANO 2009](https://ieeexplore.ieee.org/document/5338150)

2. **Ternary gate primitives**: Three fundamental inverters exist — Standard Ternary Inverter (STI, 6 transistors), Positive Ternary Inverter (PTI, 2 transistors), Negative Ternary Inverter (NTI, 2 transistors). Ternary NAND/NOR gates built from two-stage designs: a binary CMOS-like first stage plus a diode-connected second stage. Ternary AND = min(x,y), Ternary OR = max(x,y) in unbalanced representation. [Source](https://www.sciencedirect.com/science/article/pii/S2772671125000191)

3. **State of the art**: Kim et al. (2020, IEEE TCAS-I) developed a complete logic synthesis methodology for low-power ternary circuits. The POSTECH ART-9 paper (2021) reports a 5-stage pipelined ternary processor using only 652 standard ternary gates in 32nm CNTFET, consuming 42.7 μW at 0.9V. For comparison, an ARM Cortex-M3 near-threshold design achieves ~3.9×10³ DMIPS/W while the CNTFET ART-9 achieves 3.06×10⁶ DMIPS/W — a ~780× improvement (though this comparison is across vastly different technology nodes and should be taken as indicative). [Source](https://ar5iv.labs.arxiv.org/html/2111.07584)

4. **Practical relevance**: CNTFET-based ternary gate libraries are mature enough for SPICE-level evaluation but not for commercial fabrication. For our experiment, we can use published gate-level power/delay/area data (from 32nm CNTFET SPICE models) as reference points rather than running our own SPICE simulations. Key parameters: Vdd=0.9V, operating frequency up to 300 MHz for optimized MAC.

---

### Topic 3: Ternary Adder and Multiplier Designs

1. **Single-trit full adder**: Uses ternary-to-binary decoders + K-map logic. The sum and carry equations are:
   - Sum = (A₂B₀ + A₁B₁ + A₀B₂) + 1·(A₁B₀ + A₀B₁ + A₂B₂)
   - Carry = 1·(A₁B₂ + A₂B₁ + A₂B₂)
   Multiple implementations exist: 55-59 CNTFET variants (TFA1/TFA2) use unary operators + ternary multiplexers. [Source](https://www.mdpi.com/2072-666X/14/5/1064) | [Mohammaden et al., MWSCAS 2020](https://ieeexplore.ieee.org/document/9184588)

2. **Single-trit multiplier**: Product and carry truth table: (1×1→product=1, carry=0); (1×2→2,0); (2×2→1,1). Uses decoder-based approach similar to the adder. K-map derived equations:
   - Product = A₂B₁ + A₁B₂ + 1·(A₁B₁ + A₂B₂)
   - Carry = 1·(A₂B₂)
   [Source](https://www.mdpi.com/2079-9292/11/9/1455)

3. **Multi-trit MAC unit**: A 5-trit MAC (equivalent to ~8-bit binary) was built as a carry-ripple multiplier + accumulator. Two designs reported: basic (7252 transistors) and optimized (6876 transistors). At 0.9V/27°C: optimized serial MAC = 4.13 ns delay, 35.71 mW power; optimized pipeline = 2.44 ns delay, 66.56 mW power. Operating frequency up to 300 MHz. [Source](https://www.mdpi.com/2079-9292/11/9/1455)

4. **Balanced ternary arithmetic**: Balanced ternary (digits −1,0,1) enables carry-free addition for certain operations and truncation = rounding (ideal approximation). Truncated ternary multipliers offer the same relative cost reduction as truncated binary multipliers. Memristor-based balanced ternary designs also exist but are less mature. [Source](https://ietresearch.onlinelibrary.wiley.com/doi/10.1049/iet-cdt.2013.0133) | [Source](https://www.sciencedirect.com/science/article/abs/pii/S0026269218304634)

5. **Practical relevance**: The 5-trit MAC unit is directly relevant as a comparison point: equivalent numeric range to 8-bit binary, with published power/delay/transistor-count data. For our experiment, we should compare binary and ternary implementations at the same numeric precision (e.g., 8-bit vs 5-trit, 16-bit vs 10-trit).

---

### Topic 4: Open-Source Ternary CPU Simulators / Emulators

1. **Tera** (C++, jorbDehmel/tera on GitHub) — A base-3 CPU simulator with 9-trit trytes (19,683 states). Uses tryte = 9 trits, tribble = 3 trits. Includes assembler (Terace), decompiler (Deco), and runtime. Instruction set includes put, cpy, incr, decr, jump, arithmetic (add, sub, mult, div, mod), I/O, and memory sector switching. ~26 instructions. Runs .tera files compiled from .tasl assembly. [Source](https://github.com/jorbDehmel/tera)

2. **Termite** (C++11, nirvanasupermind/termite) — A 16-trit balanced ternary RISC VM with trytes of 8 trits and big-endian words of 16 trits. Addressable memory: 3¹⁶ = 43,046,721 trytes. Clock rate ~450 kHz. Documentation and examples included. [Source](https://github.com/nirvanasupermind/termite)

3. **SBTCVM** (Python, SBTCVM/SBTCVM-Gen2-9) — Simple Balanced Ternary Computer Virtual Machine. Python-written VM simulating balanced ternary. Features several compiled languages for ternary software development. Most mature for software experimentation. [Source](https://github.com/SBTCVM/SBTCVM-Gen2-9)

4. **setun70-emulator** (Python/HTML, Zaneham/setun70-emulator) — A faithful emulator of the Setun-70 architecture. Includes full implementation-ready specification (balanced ternary, 6-trit trytes, two-stack architecture, 27-page memory model with 81 syllables per page). Most historically accurate. [Source](https://github.com/Zaneham/setun70-emulator)

5. **Ternuino** (el-dockerr/ternuino.cpu.simulator) — Ternary CPU simulator designed to demonstrate advantages of three-state logic over binary. Virtual simulation of a planned small computer. [Source](https://github.com/el-dockerr/ternuino.cpu.simulator)

6. **Practical relevance**: For our experiment, **SBTCVM** and **Termite** are the most suitable starting points for building a comparison framework — both support balanced ternary, have documented ISAs, and are actively maintained. The setun70-emulator is valuable as a historically accurate reference but its architecture is idiosyncratic (postfix notation, no classic "word"). **Tera**'s 9-trit tryte is a reasonable modern choice. We could extend one of these with a binary-equivalent mode for direct comparison.

---

### Topic 5: RISC-V vs Ternary ISA Comparison Methodology

1. **POSTECH ART-9 paper (2021)** — The most rigorous published framework. Key methodology:
   - **Software-level compiling framework**: Compiles C → RV-32I assembly → ternary assembly via instruction mapping (handling unmatched instructions with primitive sequences), operand conversion (ternary representation of immediates, register renaming for fewer GP registers), and redundancy checking (duplicate removal, branch target recalculation).
   - **Hardware-level evaluation framework**: Cycle-accurate simulator + gate-level analyzer + performance estimator. Accepts technology property descriptions (delay/power of primitive blocks) for target-agnostic analysis.
   - **Benchmark**: Dhrystone, bubble sort, GEMM, sobel filter.
   - **Results**: ART-9 (9-trit ISA, 24 instructions) achieves 0.42 DMIPS/MHz with 5-stage pipeline. Reduces memory cells by 54% vs RV-32I and 17% vs ARMv6M.
   - [Source](https://ar5iv.labs.arxiv.org/html/2111.07584)

2. **Binary vs ternary adder/multiplier comparison (1908.07299)** — Notes that most papers compare implementations of ternary adders/multipliers without proper binary baselines. Recommends comparing at the same computing capability: 1-bit vs 1-trit blocks, then scaling. This is a key methodological point for our experiment. [Source](https://arxiv.org/pdf/1908.07299)

3. **RISC-V-to-ternary pipeline compilation (USN thesis, 2024)** — Proposes a pipeline to compile C programs to a ternary equivalent of RV-32I without modifying source code. Validates the concept of ISA-agnostic benchmarking using standard C benchmarks. [Source](https://openarchive.usn.no/usn-xmlui/bitstream/handle/11250/3169529/no.usn:wiseflow:7224706:60851784.pdf)

4. **Practical relevance**: The ART-9 methodology is directly applicable: (1) define equivalent ISAs with comparable instruction counts; (2) compile benchmark C programs to both ISAs; (3) compare memory footprint, cycle count, and estimated power/delay. The key methodological challenge is ensuring the comparison is fair — different word sizes (9-trit vs 32-bit RV) mean different numeric ranges, so benchmarks must be scaled to equivalent precision.

---

### Topic 6: Theoretical Analysis — Ternary vs Binary Advantages and Disadvantages

1. **Radix economy**: The classic cost function E(B,N) = B × log_B(N) gives the optimal radix as e ≈ 2.718, making 3 the best integer base. However, this function was derived for 1950s vacuum tube ring counters where each digit cost B triodes. The original source (High Speed Computing Devices, 1950) immediately cautions: "these assumptions are only approximately valid, and the choice of 2 as a radix is frequently justified on more complete analysis." [Source](https://en.wikipedia.org/wiki/Radix_economy) | [Revisiting Radix Economy](https://saweis.net/posts/Revisiting-Radix-Economy.html)

2. **Landauer principle generalization**: One trit carries log₂(3) ≈ 1.585 bits. The minimum energy to erase one trit is kBT·ln(3), but per bit this works out to kBT·ln(2) — identical to binary. So at the thermodynamic limit, ternary has no fundamental energy disadvantage. [Source](https://pmc.ncbi.nlm.nih.gov/articles/PMC7514495/)

3. **Information density**: Ternary packs more information per digit than binary. An n-trit number represents 3ⁿ values vs 2ⁿ for n-bit. This translates to fewer interconnects for the same numeric range — a key advantage in modern chips where interconnect dominates area (~70% of chip area is interconnects, 20% insulation, 10% devices). [Source](https://www.americanscientist.org/article/third-base) | [Quanta Magazine](https://www.quantamagazine.org/how-base-3-computing-beats-binary-20240809/)

4. **Balanced ternary specific advantages**: No signed/unsigned distinction (eliminates half of conditional instructions). Truncation = rounding (best approximation). Error characteristics are symmetric. Carry-free addition possible for certain operations. [Source](https://www.computer-museum.ru/english/setun.htm) | [IET Computers & Digital Techniques, 2013](https://ietresearch.onlinelibrary.wiley.com/doi/10.1049/iet-cdt.2013.0133)

5. **Key disadvantages**: (a) No stable 3-state device comparable to the CMOS transistor pair — every ternary implementation is built from binary-like devices with multi-Vt trickery; (b) Ternary gates require more transistors per gate (e.g., STI = 6 transistors vs binary inverter = 2), partially offsetting wiring reduction benefits; (c) Commercial ecosystem entirely binary — no ternary EDA tools, standard cells, or fabrication processes exist.

6. **Practical relevance**: For our experiment, we must realistically model both the wiring reduction advantage AND the per-gate transistor overhead. The true comparison depends on the device technology: with CNTFETs (where multi-Vt comes naturally), ternary may be competitive; with scaled CMOS, ternary requires complex multi-Vt implants that add cost.

---

### Topic 7: Cycle-Accurate Simulator Performance Benchmarks

1. **gem5**: The gold standard for cycle-accurate architectural simulation. Models detailed CPU pipelines (in-order, out-of-order), caches, DRAM timing. Extremely slow — typically 0.5 to a few MIPS for full-system simulation. Used for研究工作 where accuracy > speed. [Source](https://cirosantilli.com/linux-kernel-module-cheat/gem5-vs-qemu.html)

2. **spike**: The RISC-V ISA simulator used as the golden reference. Functional simulation (not cycle-accurate). Much faster than gem5 but does not model timing. Suitable for functional validation of our ternary ISA.

3. **mcQEMU**: A cycle-accurate extension of QEMU using dynamic binary translation. Achieves 35 MIPS (system-mode in-order), 25 MIPS (system-mode OoO), and up to 65 MIPS (user-mode in-order). ~15% average timing error vs real hardware. About 3.5×–4.9× slower than QEMU ICount mode. [Source](https://carrv.github.io/2023/papers/CARRV2023_paper_5_Cao.pdf) | [DSD 2020 paper](https://conferences.computer.org/dsd/pdfs/DSD2020-3gccs2DX4TPUFhzwStqjoz/953500a081/953500a081.pdf)

4. **Other simulators by speed**: Sniper (~0.4 MIPS, 19.8% error), ZSim (~21 MIPS, 10% error), TQSim (~13 MIPS, 7.3% error). All are user-mode only. For full-system simulation, mcQEMU is the fastest cycle-accurate option.

5. **Practical relevance**: For our ternary-vs-binary comparison, we don't need full-system simulation — user-mode functional simulation with cycle counts is sufficient. The ART-9 authors used a custom cycle-accurate simulator with their own gate-level analyzer. We could adopt a similar approach: implement both ISAs in a common simulation framework (e.g., extending **spike** for RISC-V and **Termite** for ternary) and compare cycle counts for benchmark programs. Speed of the simulator itself is not critical for our use case (benchmarking, not production).

---

### Topic 8: Gate-Level Energy Modeling — McPAT and Ternary Logic

1. **McPAT (2009)**: The standard architectural power/area/timing modeling framework for binary CMOS processors. Models from 90nm to 22nm. Covers in-order and OoO cores, NoCs, caches, memory controllers. Uses analytical formulas for per-access energy (e.g., ALU: per_access_energy = 1.15/1e9/4/1.3/1.3 × Vdd × ...). **No built-in support for multi-valued logic.** [Source](http://shiftleft.com/mirrors/www.hpl.hp.com/techreports/2009/HPL-2009-164.html) | [McPAT original paper](https://snu.elsevierpure.com/en/publications/mcpat-an-integrated-power-area-and-timing-modeling-framework-for-/)

2. **McPAT-Calib (2021)**: Extends McPAT to 7nm RISC-V BOOM core with ML-based calibration. Uses active learning to reduce calibration cost by 50% while maintaining accuracy. Still binary-only. [Source](https://github.com/iflow-mcp/zhaijw18-mcpat-calib-public)

3. **TReMo+ (2021)**: Models ternary and binary ReRAM-based memories with flexible write-verification. Not for logic, but demonstrates that ternary memory modeling is feasible with reasonable extensions. [Source](https://www.frontiersin.org/journals/nanotechnology/articles/10.3389/fnano.2021.765947/full)

4. **Ternary gate-level analysis**: Without a McPAT-equivalent tool, ternary circuit power analysis is done by:
   - SPICE simulation of custom ternary gate libraries (using CNTFET models for 32nm or below).
   - Gate-level Verilog netlists with power characterization per standard cell.
   - Analytical formulas based on transistor counts, switching activity, and per-transistor energy.
   The ART-9 paper used a custom gate-level analyzer with defined technology properties. [Source](https://ar5iv.labs.arxiv.org/html/2111.07584)

5. **Practical relevance**: For our experiment, we have two options for energy comparison:
   - **Option A (Simpler)**: Use published CNTFET gate-level data (transistor counts, power per gate, delay) to estimate total processor energy analytically.
   - **Option B (More rigorous)**: Build a custom power model by characterizing ternary standard cells in SPICE, then use activity factors from cycle-accurate simulation.
   Option A is feasible within our scope. We would extend McPAT-like formulas by replacing binary gate energy with equivalent ternary gate data from the literature. **No existing tool directly supports this** — we will need custom scripting.

---

## Sources

### Kept Sources (Directly Referenced)

1. **Brusentsov & Alvarez, "Ternary Computers: The Setun and the Setun 70"** — IFIP AICT 357, 2011. Primary source on Setun/Setun-70 architecture from the chief designer. [Source](https://dl.ifip.org/db/conf/ifip9/sorucom2006/BrusentsovA06.pdf)

2. **Russian Virtual Computer Museum — "Development of ternary computers at MSU"** — Detailed engineering history of the Setun project, including the threshold-logic implementation details. [Source](https://www.computer-museum.ru/english/setun.htm)

3. **Zaneham/setun70-emulator — Implementation-ready spec** — Complete balanced ternary architecture specification with instruction set, memory model, stack architecture, and encoding reference. [Source](https://github.com/Zaneham/setun70-emulator/blob/main/setun70_spec.md)

4. **Kam et al., "Design and Evaluation Frameworks for Advanced RISC-based Ternary Processor" (ART-9)** — POSTECH, 2021. The key reference for RISC-V-to-ternary comparison methodology and the most complete ternary processor design in the literature. [Source](https://ar5iv.labs.arxiv.org/html/2111.07584)

5. **Mohammaden et al., "CNTFET-Based Ternary Multiply-and-Accumulate Unit"** — Electronics, 2022. Detailed 5-trit MAC power/delay/transistor-count data and CNTFET ternary gate library. [Source](https://www.mdpi.com/2079-9292/11/9/1455)

6. **Kim et al., "A Logic Synthesis Methodology for Low-Power Ternary Logic Circuits"** — IEEE TCAS-I, 2020. Systematic ternary logic synthesis including gate library characterization. [Source](https://ieeexplore.ieee.org/document/9127850)

7. **"Noise tolerant and power optimized ternary combinational circuits for ALU"** — e-Prime, 2025. Recent (2025) survey of CNTFET ternary circuits including TMUX-based adders and multipliers. [Source](https://www.sciencedirect.com/science/article/pii/S2772671125000191)

8. **"Ternary Full Adder Designs Employing Unary Operators and Ternary Multiplexers"** — Micromachines (MDPI), 2023. Two optimized TFA designs with 55/59 CNTFETs. [Source](https://www.mdpi.com/2072-666X/14/5/1064)

9. **"Toward efficient implementation of basic balanced ternary arithmetic operations in CNFET technology"** — Microelectronics Journal, 2019. Focused on balanced ternary (not unbalanced). [Source](https://www.sciencedirect.com/science/article/abs/pii/S0026269218304634)

10. **"Efficient Ternary Logic Circuits Optimized by Ternary Arithmetic Algorithms"** — Friedman group, U. Rochester, 2024. Latest ternary arithmetic circuit designs with algorithmic optimizations. [Source](https://hajim.rochester.edu/ece/sites/friedman/papers/TEmerging_24.pdf)

11. **jorbDehmel/tera** — Base-3 CPU simulator with 9-trit trytes, assembler, decompiler. C++ implementation. [Source](https://github.com/jorbDehmel/tera)

12. **nirvanasupermind/termite** — 16-trit balanced ternary RISC VM in C++11, ~450 kHz clock. [Source](https://github.com/nirvanasupermind/termite)

13. **SBTCVM/SBTCVM-Gen2-9** — Simple Balanced Ternary Computer VM in Python with compiled languages. [Source](https://github.com/SBTCVM/SBTCVM-Gen2-9)

14. **"Comparing binary and ternary adders and multipliers"** — arXiv:1908.07299. Key methodological note on fair comparison at equivalent computing capability. [Source](https://arxiv.org/pdf/1908.07299)

15. **"Generalization of the Landauer Principle for Computing Devices Based on Many-Valued Logic"** — Entropy, 2019. Proves Landauer bound per bit is identical for binary and ternary. [Source](https://pmc.ncbi.nlm.nih.gov/articles/PMC7514495/)

16. **"Optimal radix choice"** — Wikipedia. Reference for radix economy formula and history. [Source](https://en.wikipedia.org/wiki/Radix_economy)

17. **saweis.net "Revisiting Radix Economy"** — Critical analysis showing the radix economy argument originated from 1950s vacuum tube ring counters and is not directly applicable to modern transistors. [Source](https://saweis.net/posts/Revisiting-Radix-Economy.html)

18. **"How Base 3 Computing Beats Binary"** — Quanta Magazine, Aug 2024. Accessible overview of ternary computing advantages. [Source](https://www.quantamagazine.org/how-base-3-computing-beats-binary-20240809/)

19. **Hayes, "Third Base"** — American Scientist, 2001. Classic article on the virtues of ternary number systems. [Source](https://www.americanscientist.org/article/third-base)

20. **McPAT: An integrated power, area, and timing modeling framework** — Li et al., 2009. The standard architecture-level power model (binary only). [Source](https://snu.elsevierpure.com/en/publications/mcpat-an-integrated-power-area-and-timing-modeling-framework-for-/)

21. **McPAT-Calib: A RISC-V BOOM Microarchitecture Power Modeling Framework** — 2021. ML-calibrated McPAT extension to 7nm. Binary only but methodology applicable. [Source](https://github.com/iflow-mcp/zhaijw18-mcpat-calib-public)

22. **QEMU-CAS: A Full-System Cycle-Accurate Simulation Framework based on QEMU** — CARRV 2023. Cycle-accurate QEMU achieving 25-65 MIPS. [Source](https://carrv.github.io/2023/papers/CARRV2023_paper_5_Cao.pdf)

23. **"Truncated ternary multipliers"** — IET Computers & Digital Techniques, 2013. Shows balanced ternary truncated multiplication saves same relative cost as binary. [Source](https://ietresearch.onlinelibrary.wiley.com/doi/10.1049/iet-cdt.2013.0133)

24. **"Design and Application of Memristive Balanced Ternary Univariate Logic Circuit"** — Micromachines (MDPI), 2023. Memristor-based balanced ternary circuits. [Source](https://www.mdpi.com/2072-666X/14/10/1895)

### Dropped Sources

- **ternary-computing.com** — Commercial site, no technical substance found.
- **General "ternary advantages" blog posts** — Unsubstantiated claims without quantitative backing.
- **Setun Wikipedia (Chinese/Russian)** — Redundant with the primary Brusentsov paper; used only for cross-referencing.
- **Multiple CNTFET ternary gate papers pre-2018** — Superseded by more recent results (Kim 2020, Mohammaden 2022).

---

## Gaps

1. **No direct ternary-vs-binary at-ISL comparison paper**: The ART-9 paper compares ternary to binary but across different technology assumptions (CNTFET vs CMOS) and different word sizes (9-trit vs 32-bit). A carefully controlled comparison at the same word-equivalent precision (e.g., 10-trit ≈ 16-bit) using the same device technology does not exist in the literature.

2. **No McPAT extension for ternary logic**: All ternary power analysis to date uses custom SPICE/gate-level flows. There is no architecture-level power estimation tool comparable to McPAT for ternary processors. We will need to build an analytical model.

3. **Limited benchmark suite for ternary**: Only the ART-9 paper reports Dhrystone on ternary. No SPEC, CoreMark, or MLperf results exist for any ternary processor. We will need to either port benchmarks or generate synthetic workloads.

4. **CNTFET fabrication status**: Despite 15+ years of research papers, CNTFET-based ternary circuits remain at the simulation-only stage. No fabricated ternary CNTFET chip has been demonstrated. This limits the credibility of any claimed power/performance advantage.

5. **Comparison at multiple precision levels**: The tradeoff between ternary and binary changes with word size. At small widths (e.g., 5-trit ≈ 8-bit), ternary's wiring advantage is large but per-gate overhead is also large. At large widths (e.g., 10-trit ≈ 16-bit), the crossover may shift. This analysis is absent from the literature.

---

## Suggested Next Steps for Experiment Design

1. **Select a common ISA baseline**: Choose a minimal RISC-V subset (RV32I minus M-extension, roughly 40 instructions) and design an equivalent ternary ISA with similar expressiveness. The ART-9's 24-instruction set is a starting point.

2. **Fix comparison at equivalent precision**: Compare 8-bit binary to 5-trit ternary, and 16-bit binary to 10-trit ternary. The 5-trit MAC literature provides direct reference data for the first comparison point.

3. **Use Termite or Tera as simulation framework**: Extend the simulator to also support a binary-equivalent mode. This gives us a common simulation platform for fair cycle-count comparison.

4. **Build an analytical power model**: Use published CNTFET gate-level data (transistor counts, per-gate power at Vdd=0.9V) to estimate processor power. Scale using McPAT-like activity factors from cycle-accurate simulation.

5. **Benchmark selection**: Start with Dhrystone (small, well-understood) and a small matrix multiply (to exercise the MAC unit). Avoid benchmarks requiring OS support (no full-system simulation needed).

6. **Publish the full framework**: The lack of a repeatable ternary-vs-binary comparison methodology is the single biggest gap in the current literature. Making our framework open-source would be a contribution in itself.