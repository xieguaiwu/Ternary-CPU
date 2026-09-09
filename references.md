# 参考文献汇编：三进制 vs 二进制 CPU 对比实验

**整理日期**: 2026-06-10  
**相关文档**: [plan-v02.md](./plan-v02.md)

---

## 一、历史先驱

### 1.1 Setun 与 Setun-70

1. **Brusentsov, N.P. and Ramil Alvarez, J.** (2011). "Ternary Computers: The Setun and the Setun 70." In: Impagliazzo, J. and Proydakov, E. (eds.) *Perspectives on Soviet and Russian Computing*. IFIP AICT vol. 357. Springer, pp. 74–80. DOI: [10.1007/978-3-642-22816-2_10](https://doi.org/10.1007/978-3-642-22816-2_10)
   - 苏联三进制计算机首席设计师的第一手技术记录。Setun (1959) 采用单地址累加器架构；Setun-70 (1970) 改用双堆栈栈机，6-trit tryte (≈9.5 bit)，81 操作码。**对本实验**: Setun-70 的堆栈架构可作为三进制 ISA 的对比参考设计。

2. **Brusentsov, N.P.** "Development of ternary computers at Moscow State University." *Russian Virtual Computer Museum*. [Link](https://www.computer-museum.ru/english/setun.htm)
   - 包含 Setun 的硬件实现细节：铁氧体磁芯 + 半导体二极管阈值逻辑元件，而非真空管或晶体管。**启示**: 三进制在 1960 年代可用更少的元件实现等效功能——这是能效优势的历史证据。

3. **Zaneham**. "setun70-emulator: Implementation-ready specification." GitHub. [Link](https://github.com/Zaneham/setun70-emulator/blob/main/setun70_spec.md)
   - 完整的 Setun-70 架构规范（平衡三进制、6-trit tryte、双堆栈、27 页 × 81 音节内存模型），可直接作为三进制 ISA 基准。

### 1.2 TERNAC 模拟器

4. **Frieder, G., Fong, A., and Chao, C.Y.** (1972). "A Balanced Ternary Computer." *SUNY at Buffalo, Department of Computer Science*, pp. 68–88.
   - 在 Burroughs B1700 二进制机器上用 FORTRAN 实现的平衡三进制模拟器。24-trit 定点字、42-trit 浮点。**启示**: 证明了三进制模拟器可以在二进制硬件上以可比速度运行——本项目的方法论前驱。

5. **Frieder, G. and Luk, C.** (1972). "Ternary computers: part 2: emulation of a ternary computer." *Proc. 5th Annual Workshop on Microprogramming (MICRO 5)*, ACM, pp. 68–73. DOI: [10.1145/776378.776393](https://doi.org/10.1145/776378.776393)

---

## 二、电路级设计

### 2.1 三进制逻辑门与标准单元

6. **Gaudet, V.C.** (2016). "A Survey and Tutorial on Contemporary Aspects of Multiple-Valued Logic and Its Application to Microelectronic Circuits." *IEEE Journal on Emerging and Selected Topics in Circuits and Systems*, vol. 6, no. 1, pp. 5–12. DOI: [10.1109/JETCAS.2016.2528040](https://doi.org/10.1109/JETCAS.2016.2528040)
   - 最佳综述：三进制逻辑入门、代数基础、电路技术（电流模/电压模/混合信号）、CNTFET 实现。**启示**: 系统理解三进制逻辑的电路级基础与挑战。

7. **Kim, S. et al.** (2020). "A Logic Synthesis Methodology for Low-Power Ternary Logic Circuits." *IEEE Trans. Circuits and Systems I*, vol. 67, no. 9, pp. 3100–3111. DOI: [10.1109/TCSI.2020.2990623](https://ieeexplore.ieee.org/document/9127850)
   - 系统化的低功耗三进制逻辑综合方法学，包含标准单元库特性数据。**启示**: 三进制逻辑综合已有成熟的 EDA 支持。

8. **Science Advances** (2025). "High-performance ternary logic circuits and neural networks based on carbon nanotube source-gating transistors." *Science Advances*, vol. 11, eadt1909. DOI: [10.1126/sciadv.adt1909](https://www.science.org/doi/10.1126/sciadv.adt1909)
   - **已流片的 CNT 三进制逻辑**——迄今唯一的实验性（非仿真）三进制 CNTFET 电路验证。**启示**: 三进制逻辑已走出纯仿真阶段。

### 2.2 三进制加法器/乘法器

9. **Dhande, A.P. and Ingole, V.T.** (2005). "Design and Implementation of 2 Bit Ternary ALU Slice." *3rd Int. Conf. SETIT 2005*, Tunisia, pp. 1–11.
   - CMOS 三进制 ALU slice 的完整设计：加法器、减法器、逻辑操作，可级联到 n 位。**启示**: 三进制 ALU 的级联设计与二进制等效。

10. **Dhande, A.P., Ingole, V.T., and Ghiye, V.R.** (2014). *Ternary Digital System: Concepts and Applications*. Rigi Publication, 132 pp. ISBN: 978-1-326-07251-5.
    - 三进制数字系统的完整教材：逻辑基础、真值表、布尔规则、逻辑族、综合与最小化。

11. **Mohammaden, A. et al.** (2022). "CNTFET-Based Ternary Multiply-and-Accumulate Unit." *Electronics*, vol. 11, no. 9, 1455. DOI: [10.3390/electronics11091455](https://doi.org/10.3390/electronics11091455)
    - 5-trit MAC (≈8-bit) 的详细数据：串行版 7252 晶体管/4.13ns/35.71mW；流水线版 6876 晶体管/2.44ns/66.56mW；300MHz。**启示**: 可直接用作三进制 vs 二进制在 8-bit 精度的对比基准。

12. **Abbasian, E. and Nayeri, M.** (2023). "A High-Speed Low-Energy One-Trit Ternary Multiplier Circuit Design in CNTFET Technology." *ECS Journal of Solid State Science and Technology*, vol. 12, no. 2, 023002. DOI: [10.1149/2162-8777/acb8d9](https://doi.org/10.1149/2162-8777/acb8d9)

13. **Chauhan, K. and Bansal, D.** (2024). "Low power CNTFET-based ternary multiplier for digital signal processing applications." *Engineering Research Express*, vol. 6, 015082. DOI: [10.1088/2631-8695/ad2243](https://doi.org/10.1088/2631-8695/ad2243)
    - 低功耗 CNTFET 三进制乘法器，30-45% 功耗降低，32nm 节点。

### 2.3 三进制存储单元

14. **Choi, Y.-E., Kim, W.-S. et al.** (2025). "Ultra-low power and 1.5 bit/cell ternary-SRAM stability modeling for always-on applications." *IEICE Electronics Express*, vol. 22, no. 7, 20250042. DOI: [10.1587/elex.22.20250042](https://doi.org/10.1587/elex.22.20250042)
    - 商用 110nm CMOS 工艺的 T-SRAM，1.5 bit/cell 存储密度。**启示**: 三进制 SRAM 的商业化可行性。

15. **Vidhyadharan, A.S. et al.** (2021). "A novel ultra-low-power CNTFET and 45 nm CMOS based ternary SRAM." *Microelectronics Journal*, vol. 112, 105033. DOI: [10.1016/j.mejo.2021.105033](https://doi.org/10.1016/j.mejo.2021.105033)

### 2.4 电流模多值逻辑

16. **Current, K.W.** (1994). "Current-mode CMOS multiple-valued logic circuits." *IEEE Journal of Solid-State Circuits*, vol. 29, no. 2, pp. 95–107. DOI: [10.1109/4.272093](https://doi.org/10.1109/4.272093)
    - 电流模 CMOS 多值逻辑系统方法：三进制反相器、NAND/NOR、锁存器、乘法器。**启示**: 提供了三进制乘法器和算术构建块的经典设计。

---

## 三、三进制 CPU 设计与对比方法论

### 3.1 现代三进制 CPU

17. **Kam, D. et al.** (2022). "Design and Evaluation Frameworks for Advanced RISC-based Ternary Processor." *DATE 2022*. arXiv: [2111.07584](https://arxiv.org/abs/2111.07584)
    - **ART-9**: 9-trit RISC 处理器，5 级流水线，24 条自定义指令。结果：比 RV32I 减少 54% 存储单元；57.8 DMIPS/W (FPGA)；3.06×10⁶ DMIPS/W (CNTFET 预估)。**启示**: 最完整的三进制 CPU 设计与对比框架——我们的实验应以此为基线扩展。

18. **Soppe, S.** (2024). "RV32I-to-REBEL: A Translator to Translate and Simulate Binary RISCV RV32I Assembly to Ternary REBEL-6 Assembly." Master's Thesis, University of South-Eastern Norway. [OpenArchive](https://openarchive.usn.no/usn-xmlui/handle/11250/3169529)
    - **REBEL-6**: 覆盖全部 RV32I 指令集的平衡三进制 ISA（双堆栈架构，受 Setun-70 启发）。**启示**: 提供了 C→RV32I→三进制汇编的完整编译流水线——解决编译器公平性问题的关键参考。

19. **TheusHen** (2025). "Ternary Ibex: MHX Core with Native Ternary Processing." GitHub. [Link](https://github.com/TheusHen/ternary-ibex)
    - 扩展 Ibex RISC-V 核支持原生三进制处理：32 个 16-trit 三进制寄存器、三进制 ALU（7 操作）、神经网络处理单元。MLPerfTiny v1.0 基准 2.68× 几何平均加速，93.75% 三进制权重存储缩减。**启示**: 首个在标准 ML 基准上的三进制加速可量化证据。

### 3.2 对比方法论

20. **"Comparing binary and ternary adders and multipliers."** arXiv: [1908.07299](https://arxiv.org/pdf/1908.07299)
    - 关键方法论提醒：大多数论文在比较三进制和二进制加减法器/乘法器时缺乏公平的二进制基线。建议在**等计算能力**下比较（1-bit vs 1-trit 模块，然后按比例缩放）。**启示**: 必须严格控制比较条件。

21. **Patterson, D. et al.** (2019). "Embench™: An Evolving Benchmark Suite for Embedded IoT Computers." *RISC-V Workshop*, Zurich. [embench.org](https://www.embench.org/)
    - 19 个嵌入式基准程序（≤64KB flash, ≤16KB RAM），替代 Dhrystone/CoreMark 的事实标准。**启示**: 应使用 Embench 而非 Dhrystone 作为基准套件。

---

## 四、开放源码模拟器

22. **jorbDehmel**. "Tera: A base-3 CPU simulator." GitHub. [Link](https://github.com/jorbDehmel/tera)
    - C++ 实现，9-trit tryte (19,683 状态)，包括汇编器(Terace)、反汇编器(Deco)、运行时。~26 条指令。

23. **nirvanasupermind**. "Termite: 16-trit balanced ternary RISC VM." GitHub. [Link](https://github.com/nirvanasupermind/termite)
    - C++11，16-trit 平衡三进制 RISC VM，8-trit tryte，大端 16-trit 字。~450 kHz 时钟。

24. **SBTCVM**. "Simple Balanced Ternary Computer Virtual Machine." GitHub. [Link](https://github.com/SBTCVM/SBTCVM-Gen2-9)
    - Python 实现，最成熟的软件实验平台，多种三进制编译语言。

25. **UEC-HPC-Lab**. "CNFET-OCL: Open Source Cell Library for Predictive CNFET Technology." GitHub. [Link](https://github.com/uec-hpc-lab/CNFET-OCL)
    - 7nm/5nm CNTFET 开放标准单元库（VS-CNFET 模型），主要为二进制但提供器件模型基础设施。

---

## 五、能效与物理基础

26. **"Generalization of the Landauer Principle for Computing Devices Based on Many-Valued Logic."** *Entropy*, 2019. DOI: [PMC7514495](https://pmc.ncbi.nlm.nih.gov/articles/PMC7514495/)
    - 每比特擦除的 Landauer 极限在三进制和二进制中相同（kBT·ln2）。**启示**: 三进制没有热力学优势，优势来自线路减少和开关活动降低。

27. **"Radix economy"** — Wikipedia. [Link](https://en.wikipedia.org/wiki/Radix_economy)
    - 底数经济函数 E(B,N) = B × log_B(N) 的最优底数为 e ≈ 2.718，3 是最接近的整数。

28. **Sawels, P.** "Revisiting Radix Economy." [Link](https://saweis.net/posts/Revisiting-Radix-Economy.html)
    - 关键批判：底数经济公式源自 1950 年代真空管环形计数器，不直接适用于现代晶体管。**启示**: 不能简单引用"底数经济"论证三进制优势，需要器件级分析。

29. **Hayes, B.** (2001). "Third Base." *American Scientist*, vol. 89, no. 6, pp. 490–494. [Link](https://www.americanscientist.org/article/third-base)
    - 经典科普：三进制数制的历史与数学之美。

30. **How Base 3 Computing Beats Binary.** *Quanta Magazine*, Aug 2024. [Link](https://www.quantamagazine.org/how-base-3-computing-beats-binary-20240809/)
    - 最新的三进制计算通俗综述，涵盖 CNTFET 进展。

---

## 六、功耗建模

31. **Li, S. et al.** (2009). "McPAT: An integrated power, area, and timing modeling framework for multicore and manycore architectures." *HPCA 2009*. DOI: [10.1109/HPCA.2009.4798260](https://ieeexplore.ieee.org/document/4798260)
    - 架构级功耗/面积/时序建模标准工具。**仅支持二进制 CMOS**。**启示**: 三进制功耗模型需扩展 McPAT 或从门级 SPICE 数据自建分析模型。

32. **Sarkar, S. et al.** (2021). "Ternary Arithmetic Logic Unit Design Utilizing Carbon Nanotube Field Effect Transistor (CNTFET) and Resistive Random Access Memory (RRAM)." *Micromachines*, vol. 12, no. 11, 1288. DOI: [10.3390/mi12111288](https://doi.org/10.3390/mi12111288)
    - 4-trit 三进制 ALU 的 CNTFET-RRAM 实现，包含功耗和延迟的门级仿真数据。

---

## 主题分组与本实验启示

| 主题 | 核心启示 |
|------|----------|
| **历史先驱** | Setun-70 和 TERNAC 证明三进制 CPU 在技术上可行；堆栈架构是公平比较的好选择 |
| **电路设计** | CNTFET 三进制逻辑门已有成熟 SPICE 数据和流片验证；5-trit ≈ 8-bit 可作为公平比较的精度点 |
| **现代三进制 CPU** | ART-9 和 Ternary Ibex 提供了直接对比数据；REBEL 提供了 RV32I→三进制编译流水线 |
| **模拟器** | Tera/Termite/SBTCVM 可做起点；或基于 gem5 框架扩展 |
| **方法论** | 公平比较需消除 ISA/编译器/存储容量三个混淆变量；Embench 是推荐的基准套件 |
| **能效** | 三进制的优势来自线路减少（互连占芯片面积 ~70%）而非热力学；门级晶体管数增加会部分抵消 |
| **差距** | 尚无 McPAT 等效的三进制功耗模型；尚无在标准基准（Embench）上的三进制 vs 二进制系统对比 |
