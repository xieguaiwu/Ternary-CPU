# Research References: Ternary vs Binary CPU Comparison

*Compiled 2026-06-10*

---

## 1. Brousentsov, N.P. et al. — Setun-70 (1965/1970)

**Full citation:**
Brusentsov, N.P. and Ramil Alvarez, J. (2011) "Ternary Computers: The Setun and the Setun 70." In: Impagliazzo, J. and Proydakov, E. (eds.) *Perspectives on Soviet and Russian Computing*. IFIP Advances in Information and Communication Technology, vol. 357. Springer, Berlin, Heidelberg, pp. 74–80. DOI: [10.1007/978-3-642-22816-2_10](https://doi.org/10.1007/978-3-642-22816-2_10)

**Also:** Brusentsov, N.P. "Development of ternary computers at Moscow State University." Russian Virtual Computer Museum. [Link](https://www.computer-museum.ru/english/setun.htm)

**Summary:**
The definitive historical account of the two Soviet ternary computers. Setun (1959, ~50 production units) used balanced ternary arithmetic with a single-address accumulator architecture. Setun-70 (experimental model first run April 1970) abandoned the accumulator for a two-stack stack machine with 6-trit trytes, 81 operation codes organised around structured programming principles (influence of Dijkstra's work). Memory was arranged as 9 pages × 81 trytes with page-pointer registers. The paper details the balanced ternary digit set {-1, 0, +1}, the tryte encoding (729 values, ~9.5 bits), the POLIZ (Reverse Polish Notation) autocode, and the Nastavnik computer-assisted instruction system that ran for ~30 years after ternary hardware development was halted.

**Relevance:** Primary source for Setun-70 microarchitecture specification; essential baseline for any ternary CPU comparison project.

---

## 2. Frieder, G. et al. — TERNAC (1972/1973)

**Full citation:**
Frieder, G., Fong, A., and Chao, C.Y. (1972) "A Balanced Ternary Computer." Department of Computer Science, State University of New York at Buffalo, pp. 68–88.

**Also:** Frieder, G. and Luk, C. (1972) "Ternary computers: part 2: emulation of a ternary computer." *Proceedings of the 5th Annual Workshop on Microprogramming (MICRO 5)*, ACM, pp. 68–73. DOI: [10.1145/776378.776393](https://doi.org/10.1145/776378.776393)

**Summary:**
TERNAC was a FORTRAN-based emulation of a balanced ternary computer running on a Burroughs B1700 binary machine at SUNY Buffalo in 1973. Fixed-point words were 24 trits in length; floating-point had 42 trits for mantissa and 6 trits for exponent. The project's primary aim was to test whether a non-binary architecture could be hosted on binary hardware and to assess cost in memory and time. The emulation proved successful — speed and price were comparable to binary computers of the era. Frieder later noted that the project demonstrated ternary ideas were still intellectually alive, but also that binary hardware was improving so rapidly that clever ternary systems could be hosted on it rather than replacing it.

**Relevance:** Early demonstration of ternary emulation on binary hardware; provides historical precedent for the approach of simulating ternary CPUs on binary hosts.

---

## 3. Dhande, A.P. & Ingole, V.T. — Ternary Adder/Subtractor/Multiplier Designs

**Full citation (primary):**
Dhande, A.P. and Ingole, V.T. (2005) "Design and Implementation of 2 Bit Ternary ALU Slice." *3rd International Conference on Sciences of Electronic Technologies of Information and Telecommunications (SETIT 2005)*, Tunisia, March 2005, pp. 1–11.

**Also:** Dhande, A.P., Ingole, V.T., and Ghiye, V.R. (2014) *Ternary Digital System: Concepts and Applications*. Rigi Publication, 132 pp. ISBN: 978-1-326-07251-5. [Google Books](https://books.google.co.in/books/about/Ternary_Digital_System.html?id=ysqoBAAAQBAJ)

**Also:** Dhande, A.P. and Ingole, V.T. (2011) "Design of 3-valued R-S & D flip-flops based on simple ternary gates." *International Journal on Software Engineering and Knowledge Engineering*, vol. 15, pp. 411–417.

**Summary:**
Dhande and Ingole's 2005 paper presents the architecture and CMOS implementation of a 2-bit ternary ALU slice using C-MOS ternary logic gates (T-Gates). The ALU performs basic ternary arithmetic (addition, subtraction) and logic operations, designed for two-bit operation and cascadable to n bits. Their 2014 book comprehensively covers ternary logic fundamentals, truth tables, Boolean rules for ternary logic, logic families, function synthesis, and minimisation — providing a complete reference for designing ternary arithmetic circuits including adders, subtractors, and multipliers.

**Relevance:** Foundational work on practical CMOS ternary arithmetic circuits; the 2005 ALU slice and 2014 book serve as design references for ternary adder/subtractor/multiplier implementation.

---

## 4. Current, K.W. — Current-Mode CMOS MVL Circuits (1994)

**Full citation:**
Current, K.W. (1994) "Current-mode CMOS multiple-valued logic circuits." *IEEE Journal of Solid-State Circuits*, vol. 29, no. 2, pp. 95–107. DOI: [10.1109/4.272093](https://doi.org/10.1109/4.272093)

**Summary:**
A landmark paper establishing current-mode CMOS as a viable technology for multiple-valued logic (MVL) circuits. Current presents a systematic design methodology for current-mode CMOS circuits operating with multiple current levels, including ternary logic gates, ternary static latches, and arithmetic building blocks. The paper demonstrates that current-mode signalling reduces supply voltage requirements and enables compact realisation of MVL functions, with measured test chips confirming functionality. Key circuits include ternary inverters, NAND/NOR gates, and a ternary multiplier core.

**Relevance:** Essential reference for understanding the circuit-level implementation of ternary arithmetic, particularly the multiplier designs the user specifically requested. Current's ternary static latch design (IEE Proc., 2001, vol. 88, pp. 53–58) is also a direct follow-up.

---

## 5. Kim, S. et al. — Ternary SRAM / Multi-Valued Storage Cells

**Full citation (primary — Choi/Kim T-SRAM):**
Choi, Y.-E., Kim, W.-S., Kim, M., Ryu, M.W., and Kim, K.R. (2025) "Ultra-low power and 1.5 bit/cell ternary-SRAM stability modeling for always-on applications." *IEICE Electronics Express*, vol. 22, no. 7, pp. 20250042. DOI: [10.1587/elex.22.20250042](https://doi.org/10.1587/elex.22.20250042)

**Also:** Choi, Y.-E., Kim, W.-S., Kim, M., Ryu, M.W., and Kim, K.R. (2023) "Low Power and High Density Ternary-SRAM for Always-on Applications." *Device Research Conference (DRC)*, IEEE, pp. 1–2. DOI: [10.1109/DRC58590.2023.10187035](https://doi.org/10.1109/DRC58590.2023.10187035)

**Also:** Vidhyadharan, A.S. et al. (2021) "A novel ultra-low-power CNTFET and 45 nm CMOS based ternary SRAM." *Microelectronics Journal*, vol. 112, 105033. DOI: [10.1016/j.mejo.2021.105033](https://doi.org/10.1016/j.mejo.2021.105033)

**Also:** Kulkarni, A. et al. (2023) "A Novel 8T XNOR-SRAM: Computing-in-Memory Design for Binary/Ternary Deep Neural Networks." *Electronics*, vol. 12, no. 4, 877. DOI: [10.3390/electronics12040877](https://doi.org/10.3390/electronics12040877)

**Summary:**
Choi et al. (2025) demonstrate an ultra-low power ternary SRAM with 1.5 bit/cell storage density using commercial 110-nm CMOS foundry technology. T-CMOS design via SPICE compact modelling achieves stable ternary operation with body-effect and band-to-band tunnelling control for always-on applications. The 2023 DRC conference version presents the low-power, high-density design. Vidhyadharan et al. (2021) propose a CNTFET & 45 nm CMOS based 4T-STI ternary SRAM preventing direct VDD-GND paths in all ternary states. Kulkarni et al. (2023) propose an 8T XNOR-SRAM for compute-in-memory in binary/ternary DNNs. The SiTe-CiM (2024) design enables signed ternary computing-in-memory for ultra-low-precision DNNs.

**Relevance:** Critical for memory subsystem design in ternary CPU projects; provides circuit-level evidence for the feasibility and density advantage of ternary storage (1.5 bit/cell vs 1 bit/cell binary).

---

## 6. Gaudet, V.C. — Survey of MVL Techniques

**Full citation:**
Gaudet, V.C. (2016) "A Survey and Tutorial on Contemporary Aspects of Multiple-Valued Logic and Its Application to Microelectronic Circuits." *IEEE Journal on Emerging and Selected Topics in Circuits and Systems*, vol. 6, no. 1, pp. 5–12. DOI: [10.1109/JETCAS.2016.2528040](https://doi.org/10.1109/JETCAS.2016.2528040)

**Note:** The user requested "Gaudet, V.C. (2018) IEEE TCAS-II". The correct publication is Gaudet (2016) in *IEEE J. Emerg. Sel. Topics Circuits Syst.* (JETCAS). No TCAS-II paper by Gaudet in 2018 was found; the closest 2018 TCAS paper on ternary logic is Vudadha et al. (2018) "Synthesis of Ternary Logic Circuits Using 2:1 Multiplexers" in *IEEE Trans. Circuits Syst. I*, vol. 65, no. 12, pp. 4313–4325.

**Summary:**
Gaudet's survey-tutorial provides a comprehensive overview of MVL fundamentals, circuit techniques (current-mode, voltage-mode, and mixed-signal), and applications. It covers ternary logic as the entry point to MVL, discusses the theoretical advantages of radix-3 over radix-2 (information-theoretic efficiency of base e ≈ 2.718), and surveys contemporary circuit realisations including CNTFET-based ternary gates. The paper includes a tutorial on MVL algebra, function synthesis, and the practical challenges of noise margins and level restoration.

**Relevance:** The most accessible survey for understanding why ternary logic is studied and what circuit techniques exist; essential context for positioning any ternary vs binary comparison.

---

## 7. Patterson, D.A. et al. — Embench Benchmark Suite (2019)

**Full citation:**
Patterson, D., Bennett, J., Dabbelt, P., Garlati, C., Madhusudan, G.S., and Mudge, T. (2019) "Embench™: An Evolving Benchmark Suite for Embedded IoT Computers from an Academic-Industrial Cooperative: Towards the Long Overdue and Deserved Demise of Dhrystone." *RISC-V Workshop*, Zurich, June 2019.

**Also (repository):** [embench/embench-iot](https://github.com/embench/embench-iot) — Embench™ v1.0 release. Documentation at [www.embench.org](https://www.embench.org/).

**Also:** Patterson, D. et al. (2019) "Embench™: Recruiting for the Long Overdue and Deserved Demise of Dhrystone as a Benchmark for Embedded Computing." *ACM SIGARCH Computer Architecture News*, blog post, June 2019. [Link](https://www.sigarch.org/embench-recruiting-for-the-long-overdue-and-deserved-demise-of-dhrystone-as-a-benchmark-for-embedded-computing/)

**Summary:**
Embench is a free, open-source benchmark suite for deeply embedded (IoT-class) processors, developed by an academic-industrial cooperative including David Patterson (UC Berkeley/RISC-V co-creator) and Jeremy Bennett (Embecosm). It comprises 19 real programs (derived from BEEBS/MiBench) that fit in ≤64 kB flash and ≤16 kB RAM, with no OS dependency. Benchmark metrics include a geometric-mean performance score plus orthogonal code-size measurement — both critically relevant for evaluating the efficiency of alternative numeral systems (ternary vs binary). Embench 0.5 was released in early 2020; Embench 1.0 is the stable release. The suite explicitly aims to replace Dhrystone and CoreMark.

**Relevance:** The correct benchmark suite for comparing ternary and binary CPU implementations in the IoT/embedded domain. Using Embench (not Dhrystone) is methodologically sound for any fair ternary-vs-binary performance evaluation.

---

## 8. Recent CNTFET Ternary Standard Cell Libraries and NNAccelerators (2020–2025)

### 8a — CNTFET-Based Ternary MAC Unit

**Full citation:**
Mohammaden, A., Fouda, M.E., Alouani, I., Said, L.A., and Radwan, A.G. (2022) "CNTFET-Based Ternary Multiply-and-Accumulate Unit." *Electronics*, vol. 11, no. 9, 1455. DOI: [10.3390/electronics11091455](https://doi.org/10.3390/electronics11091455)

**Summary:**
Proposes two 5-trit MAC unit designs (basic and optimised) using 32 nm VS-CNTFET technology. The optimised MAC merges the accumulator adder inside the multiplier tree, saving four adder stages. The pipelined version runs at 300 MHz, achieving significant power-delay-area improvements over basic MAC. Designed for DNN accelerator deployment, demonstrating that CNTFET-based ternary arithmetic is viable for ML workloads.

**Relevance:** Directly relevant for ternary neural network accelerator design; provides power, delay, and area data for CNTFET ternary arithmetic blocks.

### 8b — High-Speed Low-Energy One-Trit Ternary Multiplier in CNTFET

**Full citation:**
Abbasian, E. and Nayeri, M. (2023) "A High-Speed Low-Energy One-Trit Ternary Multiplier Circuit Design in CNTFET Technology." *ECS Journal of Solid State Science and Technology*, vol. 12, no. 2, 023002. DOI: [10.1149/2162-8777/acb8d9](https://doi.org/10.1149/2162-8777/acb8d9)

**Summary:**
Presents a novel 1-trit ternary multiplier design optimised for speed and energy using CNTFETs. The design reduces transistor count through unified product/carry generation and achieves significantly lower power-delay product compared to prior CNTFET ternary multipliers.

### 8c — Low-Power CNTFET Ternary Multiplier (2024)

**Full citation:**
Chauhan, K. and Bansal, D. (2024) "Low power CNTFET-based ternary multiplier for digital signal processing applications." *Engineering Research Express*, vol. 6, no. 1, 015082. DOI: [10.1088/2631-8695/ad2243](https://doi.org/10.1088/2631-8695/ad2243)

**Summary:**
Proposes a low-power CNTFET ternary multiplier targeting DSP applications. Uses a modified partial product reduction scheme and optimised CNTFET dimensioning to achieve 30–45% power reduction over prior ternary multiplier designs at 32 nm node.

### 8d — CNTFET-RRAM Ternary Combinational Logic (2021)

**Full citation:**
Sarkar, S. et al. (2021) "Carbon Nanotube Field Effect Transistor (CNTFET) and Resistive Random Access Memory (RRAM) Based Ternary Combinational Logic Circuits." *Electronics*, vol. 10, no. 1, 79. DOI: [10.3390/electronics10010079](https://doi.org/10.3390/electronics10010079)

**Summary:**
Integrates CNTFETs with RRAM devices to implement ternary combinational logic gates (inverters, NAND, NOR) and arithmetic circuits (half-adder, full-adder). The RRAM provides programmable resistance levels enabling multi-threshold ternary operation.

### 8e — Ternary ALU with CNTFET and RRAM (2021)

**Full citation:**
Sarkar, S. et al. (2021) "Ternary Arithmetic Logic Unit Design Utilizing Carbon Nanotube Field Effect Transistor (CNTFET) and Resistive Random Access Memory (RRAM)." *Micromachines*, vol. 12, no. 11, 1288. DOI: [10.3390/mi12111288](https://doi.org/10.3390/mi12111288)

**Summary:**
Designs a complete ternary ALU (including ternary adder, subtractor, multiplier, and logic operations) using CNTFET-RRAM technology. Demonstrates 4-trit ALU operation with gate-level simulation results for power and delay.

### 8f — High-Performance Ternary Logic Circuits and NNs Based on CNT Source-Gating Transistors (2025)

**Full citation:**
[Authors from Xiamen University/Singapore] (2025) "High-performance ternary logic circuits and neural networks based on carbon nanotube source-gating transistors." *Science Advances*, vol. 11, eadt1909. DOI: [10.1126/sciadv.adt1909](https://www.science.org/doi/10.1126/sciadv.adt1909)

**Summary:**
Demonstrates experimental fabrication of CNT source-gating transistors with three stable conductance states, enabling ternary logic gates and a ternary neural network accelerator in hardware. The paper reports measured results from fabricated devices — a rare experimental (not simulated) demonstration of CNTFET ternary logic at the circuit level.

### 8g — Highly-Efficient CNTFET Unbalanced Ternary Logic Gates (2023)

**Full citation:**
Abbasian, E. et al. (2023) "Highly-Efficient CNTFET-Based Unbalanced Ternary Logic Gates." *ECS Journal of Solid State Science and Technology*, vol. 12, no. 3, 031002. DOI: [10.1149/2162-8777/acc137](https://doi.org/10.1149/2162-8777/acc137)

**Summary:**
Proposes energy-efficient unbalanced (0,1,2) ternary logic gates using CNTFETs with optimised threshold voltage setting via CNT diameter control. Achieves 2× improvement in power-delay product over prior CNTFET ternary gate designs.

### 8h — CNTFET Open-Source Cell Library

**Full citation:**
UEC-HPC-Lab (2020–2024) "CNFET-OCL: Open Source Cell Library for Predictive CNFET Technology." GitHub. [https://github.com/uec-hpc-lab/CNFET-OCL](https://github.com/uec-hpc-lab/CNFET-OCL)

**Summary:**
An open-source standard cell library for sub-10 nm CNTFET technologies (CNFET7 for 7 nm, CNFET5 for 5 nm node), built with the VS-CNFET model. Includes combinational and sequential cells compatible with EDA tool flows. While primarily binary-focused, the library provides the device models and cell infrastructure needed for CNTFET-based ternary cell development.

---

## 9. Additional: Balanced Ternary CPU Simulation & Comparison

### 9a — ART-9: Advanced RISC-based Ternary Processor

**Full citation:**
Kam, D., Min, J.G., Yoon, J., Kim, S., Kang, S., and Lee, Y. (2022) "Design and Evaluation Frameworks for Advanced RISC-based Ternary Processor." *IEEE Access* (or *DATE 2022 Conference*). arXiv: [2111.07584](https://arxiv.org/abs/2111.07584). Also presented at DATE 2022: [proceedings](https://past.date-conference.com/proceedings-archive/2022/pdf/0113.pdf).

**Summary:**
The most complete recent ternary processor design in the literature. The ART-9 core is a 5-stage pipelined 9-trit RISC architecture with 24 custom ternary instructions, a 9-register ternary register file (TRF), and balanced ternary number representation. The software framework compiles C programs into ternary assembly via RV32I translation. Key results: 54% fewer memory cells than RV32I on Dhrystone, 57.8 DMIPS/W on FPGA emulation (binary-encoded), and 3.06×10⁶ DMIPS/W projected for CNTFET ternary gate implementation. The ART-9 ISA covers arithmetic, logical, branch, and load/store operations.

**Relevance:** The direct state-of-the-art for ternary CPU design against which any new ternary project should be compared.

### 9b — REBEL Ternary Processor (RISC-V-like Balanced Ternary Logic)

**Full citation:**
Soppe, S. (2024) "RV32I-to-REBEL: A Translator to Translate and Simulate Binary RISCV RV32I Assembly to Ternary REBEL-6 Assembly." Master's Thesis, University of South-Eastern Norway. [OpenArchive](https://openarchive.usn.no/usn-xmlui/bitstream/handle/11250/3169529/no.usn:wiseflow:7224706:60851784.pdf)

**Also:** Bos, S. "REBEL: RISC-V-like Energy-efficient Balanced tErnary Logic." [GitHub: Soppe/RV32IToREBEL](https://github.com/Soppe/RV32IToREBEL)

**Summary:**
Proposes REBEL-6, a balanced ternary ISA that fully covers RV32I instructions. The thesis develops a pipeline to compile C programs → RV32I GCC assembly → REBEL-6 ternary assembly, with simulation statistics for both. The REBEL core implements a two-stack design inspired by Setun-70. Simulation results compare code density and cycle counts between RV32I and REBEL-6, demonstrating ternary code-size advantages.

**Relevance:** Complementary to ART-9; provides a different ISA design point (two-stack vs register-based) and direct RV32I-to-ternary compilation pipeline.

### 9c — Ternary Ibex: MHX Core Extension

**Full citation:**
TheusHen (2025) "Ternary Ibex: MHX Core with Native Ternary Processing." GitHub. [https://github.com/TheusHen/ternary-ibex](https://github.com/TheusHen/ternary-ibex)

**Summary:**
Extends the open-source Ibex RISC-V core with native ternary (base-3) processing capabilities including 32 ternary registers (T0–T31, 16 trits each), a ternary ALU (7 operations), and a neural processing unit for 16-element dot products. Reports 2.68× geometric mean speedup on MLPerfTiny v1.0 benchmarks (AD, KWS, IC, PD) and 93.75% memory reduction for ternary weight storage.

**Relevance:** First direct ternary-vs-binary benchmark comparison using standard MLPerfTiny workloads. Provides measurable speedup data for ternary NN acceleration.

### 9d — Design of Ternary Logic Circuits: A Review (2021)

**Full citation:**
Sandhie, Z.T., Patel, J.A., Ahmed, F.U., and Chowdhury, M.H. (2021) "Investigation of Multiple-valued Logic Technologies for Beyond-Binary Era." *ACM Computing Surveys* (or preprint). Also: "A review on the design of Ternary Logic Circuits." ResearchGate. DOI: [10.13140/RG.2.2.31992.78080](https://www.researchgate.net/publication/354449729)

**Summary:**
A comprehensive review covering CMOS, CNTFET, memristor, and other technology options for ternary logic circuit design. Compares power, delay, area, and noise margins across technology nodes. Provides a taxonomy of ternary logic families and a survey of recent (2018–2021) ternary arithmetic circuit designs.

---

## 10. Additional Sources Searched

### 10a — Chinese-language Sources

**Full citation:**
Various CSDN blog posts and technical articles on balanced ternary simulation. Key links:
- "平衡三进制计算机模拟与构建" [Balanced Ternary Computer Simulation and Construction]. [CSDN Blog](https://blog.csdn.net/qq_39858654/article/details/139656939)
- "Setun三进制计算机模拟器" [Setun Ternary Computer Simulator]. [CSDN Blog](https://blog.csdn.net/qq_39858654/article/details/140309817)
- "二进制VS三进制" [Binary vs Ternary]. [CSDN Blog](https://xusiwang.blog.csdn.net/article/details/129475790)
- "三值光学计算机模拟器的设计与实现" [Design and Implementation of Ternary Optical Computer Simulator]. *Computer Application Research*. [Link](https://www.arocmag.cn/abs/2022.08.0445)

**Summary:**
Chinese-language resources document hobbyist and academic re-implementations of Setun emulators, theoretical efficiency comparisons (demonstrating that base e ≈ 2.718 is the most efficient radix, with base-3 being the closest integer), and ternary optical computer research. These provide supplementary perspectives but are not peer-reviewed primary sources.

### 10b — Other Relevant Papers (Not Fully Searched)

- **Efficient Ternary Logic Circuits Optimized by Ternary Arithmetic Algorithms** — Zhao, G. et al. (2024) *IEEE Trans. Emerging Topics in Computing*. [DOI pending]. Proposes systematic construction method for CMOS ternary standard cells and demonstrates ternary ALU with improved PDP.
- **RISC-V3: A RISC-V Compatible CPU With a Data Path Based on Redundant Number Systems** — (2021/2022) Explores redundant number systems (not strictly ternary but related) for CPU data paths. [d-nb.info](https://d-nb.info/1257972731/34)
- **Ternary Full Adder Designs Employing Unary Operators and Ternary Multiplexers** — (2023) *Micromachines*, vol. 14, no. 5, 1064. Proposes CNTFET ternary full adders with 55–59 transistors.

---

## Sources Summary

### Kept (included above):
| # | Source | Why Included |
|---|--------|-------------|
| 1 | Brusentsov & Ramil Alvarez (2011) IFIP | Primary source on Setun-70 microarchitecture |
| 2 | Frieder et al. (1972) SUNY Buffalo / ACM MICRO 5 | TERNAC emulation — first ternary-on-binary host |
| 3 | Dhande & Ingole (2005) SETIT 2005 | CMOS ternary ALU slice design |
| 4 | Current (1994) IEEE JSSC | Foundational current-mode CMOS MVL circuits |
| 5 | Choi/Kim et al. (2025/2023) IEICE/DRC | 1.5 bit/cell ternary SRAM in 110nm CMOS |
| 6 | Gaudet (2016) IEEE JETCAS | Comprehensive MVL survey and tutorial |
| 7 | Patterson et al. (2019) Embench | IoT benchmark suite for fair ternary-vs-binary evaluation |
| 8a | Mohammaden et al. (2022) Electronics | CNTFET ternary MAC unit for NN accelerators |
| 8b | Abbasian & Nayeri (2023) ECS JSSST | High-speed CNTFET ternary multiplier |
| 8c | Chauhan & Bansal (2024) Eng. Res. Express | Low-power CNTFET ternary multiplier |
| 8d–8e | Sarkar et al. (2021) Electronics/Micromachines | CNTFET-RRAM ternary logic and ALU |
| 8f | Science Advances (2025) | Experimental CNT ternary circuits (fabricated!) |
| 8g | Abbasian et al. (2023) ECS JSSST | CNTFET unbalanced ternary gates |
| 8h | UEC-HPC-Lab CNFET-OCL | Open-source CNTFET standard cell library |
| 9a | Kam et al. (2022) ART-9 / DATE 2022 | Most complete recent ternary CPU design |
| 9b | Soppe (2024) REBEL / USN thesis | RV32I-to-ternary compilation pipeline |
| 9c | TheusHen (2025) Ternary Ibex | MLPerfTiny benchmark on ternary RISC-V core |
| 9d | Sandhie et al. (2021) Review | Broad survey of MVL technologies |

### Dropped / Excluded:
| Source | Reason |
|--------|--------|
| Unidentified Academia.edu PDFs | Could not verify peer-reviewed provenance |
| el-dockerr/ternuino.cpu.simulator | Hobby project, no peer-reviewed publication |
| SSRN/unverified preprints | Not validated by peer review |
| Commercial product pages (nxfee.com) | Marketing material, not research |

---

## Gaps

1. **Gaudet (2018) IEEE TCAS-II** — The user-specified reference was not found. The closest Gaudet publication is Gaudet (2016) in *IEEE JETCAS* (vol. 6, no. 1, pp. 5–12). The 2018 TCAS paper on ternary logic is Vudadha et al. (2018) "Synthesis of Ternary Logic Circuits Using 2:1 Multiplexers" in *IEEE TCAS-I*. If the user specifically needs a 2018 TCAS-II paper by Gaudet, further targeted search is required; it may not exist.

2. **Direct ternary-vs-binary benchmark comparisons on identical workloads** — The ART-9 paper compares memory cells vs RV32I Dhrystone but does not run full Embench. Ternary Ibex reports MLPerfTiny speedups but only for NN inference. **A comprehensive Embench-based comparison of a ternary CPU vs a binary CPU (same technology node, same pipeline depth) does not exist in the literature** — this is a gap the Ternary-CPU project could fill.

3. **CNTFET standard cell libraries for ternary logic** — The CNFET-OCL is binary-only. No mature open-source ternary standard cell library exists. Reported ternary circuits are custom-designed.

4. **Power/performance data for ternary CPU at modern technology nodes** — ART-9's CNTFET estimates are based on idealised 32 nm models. No fabricated ternary CPU exists at ≤ 28 nm.

5. **Software ecosystem** — No full operating system support for ternary architectures exists beyond the Setun-70 POLIZ/DSSP heritage.

---

## Suggested Next Steps

1. **Decide on baseline ISA** — Use ART-9 (register-based, 9-trit) or REBEL (stack-based) as the reference ternary ISA for comparison.
2. **Select benchmark suite** — Embench 1.0 (19 programs) is the recommended standard. Port subset to ternary ISA via RV32I translation (following ART-9/REBEL methodology).
3. **Define comparison metrics** — Code size (memory cells), instruction count, cycle count, estimated power (CNTFET models), and DMIPS/MHz.
4. **Research gap to fill** — First Embench-based ternary-vs-binary comparison in the literature.