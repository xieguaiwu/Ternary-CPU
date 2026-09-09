# 三进制 vs 二进制 CPU 大规模模拟对比实验 — 行动方案 v03

**文档版本**: v0.3 — 修订版（响应 Momus v02 审查意见）  
**项目代号**: Ternary-CPU  
**日期**: 2026-06-10  
**状态**: 研究提案修订版

---

## 修订说明

本版针对 v01 的 Momus 审查结果进行了系统修订，主要变更：

| 问题 | 严重程度 | v02 → v03 处理方法 |
|------|:--------:|-------------|
| 混淆变量（ISA/编译器/寄存器容量） | 🔴 blocking | 新增 20-trit T20M 对照组 + 混淆变量声明表 + 寄存器数量统一为 32 |
| 统计检验力不足 (n=5) | 🔴 blocking | n→30；配对 t 检验；Cohen's d + 95% CI；预注册 ≤3 primary endpoints |
| 模拟速度/开发周期重估 | 🔴 blocking | 200 KIPS；12 月；gem5 框架 + 接口分析表 |
| 基准选择偏见 | 🔴 blocking | 移除 B3/B6/B14；新增 Embench |
| 寄存器信息容量不对等 (27t vs 32b) | 🔴 blocking | **T20M (20-trit, 32 regs) + 混淆变量声明** |
| 参考文献缺失 | 🔴 blocking | 32 条引用 + Related Work 章节 |
| 缺失相关工作章节 | 🔴 blocking | §3 新增对比表 + 差距分析 |
| 能效模型简化 | 🟡 major | 功能单元因子 + 互连 + T-SRAM + 短路功耗 + 漏电流 |
| §2 冗余、§5 操作手册化 | 🟡 major | 压缩 + 附录 + DEPLOY.md |
| 定量预测 / 截断表述 / 移位量编码 | 🟡 major | 全部修正 |
| **新: 寄存器数量混淆** | 🔴 blocking | T20M/T27M 寄存器数**统一为 32**（与 RV32I 一致）|

---

## 目录

1. [研究背景与动机](#1-研究背景与动机)
2. [理论基础](#2-理论基础)
3. [相关工作](#3-相关工作)
4. [模拟器架构设计](#4-模拟器架构设计)
5. [ISA 设计](#5-isa-设计)
6. [基准测试套件设计](#6-基准测试套件设计)
7. [能效模型](#7-能效模型)
8. [远程服务器部署方案](#8-远程服务器部署方案)
9. [数据处理与分析方案](#9-数据处理与分析方案)
10. [预期结果与分析框架](#10-预期结果与分析框架)
11. [项目时间线与里程碑](#11-项目时间线与里程碑)
12. [未来工作](#12-未来工作)
13. [参考文献](#13-参考文献)

附录: A. 模拟器代码树 / B. 二进制基础（简要） / C. DEPLOY.md 索引

---

## 1. 研究背景与动机

### 1.1 问题的提出

自香农 1938 年将布尔代数应用于开关电路以来，二进制逻辑主导了数字计算近一个世纪。从信息论角度，二进制并非最优进制——以 e ≈ 2.718 为底的进制理论上具有最高信息存储效率。三进制（基数为 3）是最接近 e 的整数进制，每个 trit 承载 log₂3 ≈ 1.585 bit 信息，理论信息密度提升 58.5%。

尽管三进制计算机在历史上曾有实践（苏联 Setun/Setun-70, 1958–1970 [1,2]；TERNAC, 1973 [3,4]），但由于成熟二进制 CMOS 生态的经济惯性，三进制从未进入主流。近年三项趋势重新点燃研究兴趣：

1. **器件层面**: CNTFET [5,6] 和 RRAM [7] 天然支持多值逻辑，使三进制门电路在物理层面成为可能。2025 年已有实验流片验证的 CNT 三进制逻辑 [8]。
2. **存储层面**: MLC/TLC/QLC NAND 和 T-SRAM (1.5 bit/cell) [9] 已在商业上证明了多值存储的经济性。
3. **架构层面**: 三元权重网络 (TWN) [10]、三进制神经网络加速器 [11] 和 Ternary Ibex [12] 表明许多计算任务不需要二进制"全精度"。

**核心研究问题**: 在同等硬件复杂度约束下，三进制 CPU 相对于二进制 CPU 在**计算吞吐量、能效、代码密度**三个维度上是否存在可量化的优势？如果存在，出现在哪类计算负载上？

### 1.2 现有研究的局限性（更新）

| 局限 | 说明 | v02 处理 |
|------|------|---------|
| 缺乏系统级模拟 | 现有工作集中在门级电路或单功能单元，缺少完整 CPU 流水线/缓存层次的系统对比 | TritonSim 双模模拟器 |
| 基准测试不足 | 多使用人工微基准，缺少标准基准套件评估 | Embench-IoT + 等逻辑基准 |
| 缺乏公平比较框架 | 三进制/二进制使用不同工艺和设计方法学，无法归因于"进制" | **等复杂度约束** + 混淆变量声明 |
| 混淆变量未被控制 | ISA/编译器/寄存器容量的差异被当作进制差异 | 20-trit 对照组 + 手工汇编统一编译 |
| 能效分析停留在理论 | 缺少包含开关活动/互连/时钟树的系统级功耗估计 | 功能单元级能耗因子 + 互连模型 |
| 无开放源码对比平台 | 现有三进制 CPU 模拟器不提供二进制对比模式 | **TritonSim 开源双模** |

### 1.3 本研究的贡献

1. **等复杂度约束对比框架**: TritonSim 双模模拟器，共享微架构参数，仅核心数据通路因进制不同而不同。
2. **双模 ISA 设计**: T20M (20-trit, ≈31.7 bit) 与 RV32I (32-bit) 信息容量等价；T27M (27-trit) 作为扩展对比点。
3. **≥30 项基准测试**: 来自 Embench-IoT + 自制基准，覆盖整数/控制/内存/信号/加密 5 类负载。
4. **系统级能效模型**: 基于功能单元级门复杂度因子 + 互连功耗 + 存储单元差异。
5. **开放源码**: 全部框架和基准开源。

### 1.4 范围与假设

- **仿真抽象层次**: 微架构级（cycle-accurate），基于 gem5 框架扩展。
- **进制约束**: 仅研究**平衡三进制** (balanced ternary, {−1,0,1})。
- **硬件约束**: 假设理想三进制逻辑门可用，通过门复杂度因子 (α/β) 做敏感性分析。
- **不研究**: 编译器优化、操作系统支持、多核/并行架构。

---

## 2. 理论基础

> 详细二进制基础内容见 [附录 B](#附录-b-二进制基础简要)。此处仅保留对实验设计有直接约束的关键定义。

### 2.1 二进制计算关键约束

- **RV32I 基线**: 32-bit 数据通路，32×32-bit 寄存器文件，47 条指令（含 M 扩展）。
- **门复杂度**: 二进制 NAND 门 ≈ 4 晶体管；32-bit CLA 加法器 ≈ 928 晶体管；32-bit 乘法器 (Booth+Wallace) ≈ 8,000 晶体管。
- **互连**: 32-bit 数据通路需 32 根信号线。

### 2.2 平衡三进制基础

**平衡三进制** (balanced ternary) 使用数字集 {−1, 0, +1}（常记为 {T, 0, 1} 或 {⊖, 0, ⊕}）。与标准（非平衡）三进制 (0,1,2) 相比，平衡三进制具有以下关键性质：

1. **天生有符号**: 无符号/有符号区分，最高位自动表示符号。
2. **截断 = 向零取整**: 小数部分截断等价于向零取整。这在统计上与对称舍入等效——正负对称分布下舍入误差的期望值为零——但**不等同于标准四舍五入**。本实验在信号处理基准中将实际测量两种表示下的量化误差。
3. **唯一表示**: 每个数有唯一的三进制表示（无+0 与 -0 歧义）。
4. **值的对称性**: −max 到 +max，表示范围对称。

**trit 与 bit 的对应关系**:

| 精度 | 二进制位数 | 三进制位数 | 信息量等价关系 |
|:----:|:----------:|:----------:|:--------------:|
| ~5 bit | 5 | 4 | 2⁵=32 ≈ 3⁴=81（三进制多 2.5× 状态） |
| ~8 bit | 8 | 5 | 2⁸=256 < 3⁵=243（几乎等价） |
| ~16 bit | 16 | 10 | 2¹⁶=65536 < 3¹⁰=59049（三进制少 10%） |
| ~32 bit | 32 | 20 | 2³²≈4.3×10⁹ ≈ 3²⁰≈3.5×10⁹（差 23%） |
| ~42.8 bit | 32 | 27 | 3²⁷≈7.6×10¹² > 2³²≈4.3×10⁹（三进制多 1,767×） |

**对本实验的约束**: 选择 20-trit (≈31.7 bit 信息量) 作为 RV32I 的等价对照组。5-trit (≈7.9 bit) 作为 8-bit 精度的微架构对比点。

### 2.3 底数经济理论

经典的底数经济函数 E(B,N) = B × log_B(N) 将 B=3 标记为最优整数底数。然而该函数源自 1950 年代真空管环形计数器 (每个数字位需要 B 个三极管) 的成本模型 [13]，不直接适用于现代 CMOS 或 CNTFET [14]。

**修正后的底数经济**: 在现代 VLSI 中，互连成本主导 (~70% 芯片面积为互连)，因此有效的底数经济应权衡：
- **布线节省**: 三进制用更少位数表示相同数字范围 → 更少的信号线。
- **门开销**: 三进制门通常需要更多晶体管 → 每个功能单元面积/功耗增加。
- **平衡点**: 取决于具体的器件技术和门实现方式。

本实验通过 α (延迟因子) 和 β (能效因子) 的敏感性扫描来捕获这一权衡。

---

## 3. 相关工作

### 3.1 对比表格

| 工作 | 年份 | ISA 设计 | 模拟器 | 基准 | 能效模型 | 开放源码 | 与本项目区别 |
|------|:----:|:--------:|:------:|:----:|:--------:|:--------:|:------------:|
| **Setun-70** [1,2] | 1970 | 双堆栈, 6-trit | 硬件实现 | 自编 | 无 | 有限 | 纯三进制，无二进制对比 |
| **TERNAC** [3,4] | 1973 | 24-trit 定点 | B1700 FORTRAN 仿真 | 自编 | 无 | 否 | 功能级模拟，无周期精确对比 |
| **ART-9** [15] | 2022 | 9-trit RISC, 24 指令 | 自研 C++ 周期精确 | Dhrystone, 4 程序 | 门级分析 | 否 | 9-trit vs 32-bit 信息量不对等 |
| **REBEL-6** [16] | 2024 | 双堆栈, 覆盖 RV32I | REBEL 模拟器 | C 基准翻译 | 无 | 是 | 功能级，无周期精确 |
| **Ternary Ibex** [12] | 2025 | 16-trit 三进制 RISC-V 扩展 | Ibex 扩展 | MLPerfTiny | 门级 | 是 | 仅 NN 加速，非通用 CPU |
| **Tera/Termite** [17,18] | 2022–24 | 自定义三进制 ISA | C++ VM | 汇编程序 | 无 | 是 | 纯三进制，无对比框架 |
| **本项目** | 2026 | T20M+T27M 双模, ~42 指令 | gem5 扩展 + 自研 | Embench-IoT + 等逻辑 | 功能单元级 + 互连 | 是 | **等复杂度对比** |

### 3.2 核心差距分析

1. **无等复杂度对比**: 所有现有工作要么只实现三进制（Setun, Tera），要么用信息量不对等的三进制 vs 二进制比较（ART-9 的 9-trit vs 32-bit）。
2. **无标准基准**: 仅 Ternary Ibex 使用了标准基准（MLPerfTiny），但没有通用 CPU 在 Embench 上的对比数据。
3. **无周期精确的双模模拟器**: TERNAC 是功能级模拟；ART-9 的自研模拟器未开放；没有在统一框架内同时支持三进制和二进制的周期精确模拟器。
4. **无系统级能效模型**: 现有功耗数据来自门级 SPICE 仿真，缺乏包含互连、时钟树、存储子系统的架构级功耗建模。

**本项目的增量贡献**: 填补上述所有四个空白。

---

## 4. 模拟器架构设计

### 4.1 设计原则

1. **唯一变量原则** (修正版): TritonSim 共享相同的缓存层次、分支预测器、流水线阶段逻辑、TLB 等微架构参数。仅以下组件因进制不同而不同：
   - 指令解码器
   - ALU 功能单元（加法器、乘法器、移位器、逻辑单元）
   - 寄存器文件
   - 内存桥接 (pack/unpack)
   
   **已知混淆变量声明**:
   | 混淆变量 | 影响方向 | 处理方法 |
   |----------|:--------:|----------|
   | ISA 不同 | 不确定性 | 手工汇编统一编写基准；指令数尽量匹配（42 vs 47）|
   | 编译器成熟度 | 偏向二进制 | 均使用手工优化汇编 |
   | 寄存器**数量** | 偏向寄存器多的架构 | **T20M/T27M 均设 32 个寄存器（与 RV32I 一致）**|
   | 寄存器信息容量 (per reg) | 偏向大三进制 | 通过 T20M (20-trit ≈ 31.7 bit) 与 RV32I (32-bit) 配对对比 |
   | 指令编码宽度 | 偏向窄编码 | T20M 15-trit 指令自动对齐取指带宽；在分析中单独讨论 I-cache 效用差异 |
   | 基准移植质量 | 不确定性 | 交叉验证功能正确性 |

2. **基于 gem5 框架**: 不重新造轮子。利用 gem5 的 CPU 模型接口，实现自定义 ISA 和 ALU，复用现有缓存/分支预测/内存系统。

3. **双模并行**: 同一模拟器支持 `--isa=rv32i` 和 `--isa=t20m`/`--isa=t27m` 模式切换。

### 4.2 模拟栈

```
┌─────────────────────────────────────────────────┐
│              基准程序 (C / 手工汇编)               │
├─────────────┬───────────────────┬───────────────┤
│   GCC ASM   │  T3-RISC ASM     │  T20M ASM     │
│  (RV32I)    │  (27-trit)       │  (20-trit)    │
├──────┴──────┴─────────┴─────────┴───────────────┤
│              TritonSim 模拟引擎                   │
│  ┌─────────────────────────────────────────────┐ │
│  │        gem5 CPU 模型 (BaseCPU)              │ │
│  │  ┌─────────┐ ┌──────────┐ ┌──────────────┐  │ │
│  │  │ 解码器  │ │ 功能单元 │ │ 寄存器文件   │  │ │
│  │  │ RV32I   │ │ RV32I    │ │ RV32I (32b)  │  │ │
│  │  │ T20M    │ │ T20M     │ │ T20M (20t)   │  │ │
│  │  │ T27M    │ │ T27M     │ │ T27M (27t)   │  │ │
│  │  └─────────┘ └──────────┘ └──────────────┘  │ │
│  ├─────────────────────────────────────────────┤ │
│  │    共享微架构 (缓存/分支预测/TLB/流水线)    │ │
│  └─────────────────────────────────────────────┘ │
├─────────────────────────────────────────────────┤
│               能效分析引擎 (Python)              │
│  ┌──────────┐ ┌──────────┐ ┌──────────────────┐ │
│  │ 活动统计 │ │ 门级建模 │ │ 功耗累加器       │ │
│  └──────────┘ └──────────┘ └──────────────────┘ │
└─────────────────────────────────────────────────┘
```

### 4.3 微架构参数

| 参数 | 值 | 说明 |
|------|:--:|------|
| 流水线深度 | 5 级 | IF→ID→EX→MEM→WB |
| 分支预测器 | GShare, 4K 条目 | 共享，进制无关 |
| L1 I-cache | 32 KB, 4-way | 共享 |
| L1 D-cache | 32 KB, 4-way | 共享 |
| L2 cache | 256 KB, 8-way | 共享 |
| TLB | 32 条目 ITLB + 32 条目 DTLB | 共享 |
| 寄存器文件 | RV32I: **32×32-bit** | T20M: **32×20-trit** | T27M: **32×27-trit** |
| 内存桥接 | — | T20M/T27M: 5-trit→1-byte pack/unpack |

### 4.4 模拟性能估算（修正版）

| 指标 | v01 估算 | v02 修正 | 依据 |
|------|:--------:|:--------:|------|
| 模拟速度 | 1 MIPS | **200 KIPS** | gem5 O3CPU + Ruby 参考数据 [19] |
| 单基准模拟量 | 10⁸ 指令 | **10⁹ 指令** | Embench 程序典型长度 |
| 单核单基准时间 | 100 s | **5,000 s** (1.4 h) | 10⁹/2×10⁵ |
| 基准总数 | 14×3组×2架构 | **8×3架构 = 24 条件** | 不含"×2组"——A/B 为分类标签非乘法因子 |
| 总模拟指令数 | 4.2×10¹⁰ | **2.4×10¹⁰** | 24 × 10⁹ |
| 单核总时间 | 420,000 s (116 h) | **120,000 s** (33 h) | 2.4×10¹⁰/2×10⁵ |
| 32 核并行 | ~4 h | **~1.1 h** | 90% 并行效率 |
| 32 核 + n=30 重复 | ~120 h | **~33 h** | 30 次重复 × 1.1 h |

**结论**: 32 核服务器上约 1.5 天可完成全部基准测试（含 30 次重复）。

### 4.5 gem5 扩展方案

本实验选择**二进制模拟三进制**策略（而非深度修改 gem5 类型系统）：每个 trit 在 C++ 中用 2-bit `uint8_t` 表示（值 0/1/2 映射到 −1/0/+1），三进制状态的存储和计算均通过标准二进制类型完成。

#### 4.5.1 需要修改的 gem5 子系统

| gem5 子系统 | 二进制假设 | 本实验的修改方案 | 预估工作量 |
|:-----------|:----------|:----------------|:--------:| 
| `StaticInst` / 解码器 | 32-bit 指令字 | 新增 `TritInst` 类，从 3 字节 (T20M) 或 4 字节 (T27M) 二进制缓存行中解包 trit 序列 | 2 周 |
| 寄存器文件 `IntRegFile` | `uint64_t` 存储 | 新增 `TritRegFile<W>` 模板，使用 `uint8_t[W][2]` 内联表示（W=20 或 27）；提供 get/set 方法 | 1 周 |
| 执行单元 `execute()` | 二进制 ALU 操作 | 新增 `TernaryALU` 类，使用 trit 数组实现三进制加/乘/移位；按 5-trit 组调用查表法优化 | 3 周 |
| 取指 `fetchPC()` | PC += 4 (32-bit instr) | `fetchPC() += instr_bytes` (T20M: +3, T27M: +4)；PC 本身保持二进制（字节地址空间） | 0.5 周 |
| 分支预测器 | 二进制 PC 值哈希 | **保持二进制 PC**：三进制模式下 PC 是字节地址，直接输入预测器（无需修改） | 0 周 |
| 访存 `LSQ` | 字节粒度 Load/Store | `TernaryLoad`/`TernaryStore` 在 LSQ 中调用 pack/unpack 函数；底层内存仍为字节数组 | 2 周 |
| 统计系统 `Stats` | 二进制计数器 | trit 模式性能指标（CPI, IPC）自动从二进制计数器派生；无需新计数器 | 0 周 |

#### 4.5.2 关键实现决策

1. **trit 内部编码**: 使用 `uint8_t` 存储每个 trit（值 0/1/2），牺牲存储效率换取实现简单性和调试便利。
2. **查表法优化**: 三进制加法/乘法按 5-trit 子块查表（3⁵×3⁵=59049 条目），与 5-trit→byte pack/unpack 对齐。
3. **PC 选择**: 保持二进制字节地址 PC，三进制指令的取指通过 `PC→byte offset→trit unpack` 序列完成。这确保分支预测器和缓存无需修改。

---

## 5. ISA 设计

### 5.1 设计决策

| 决策 | 选择 | 理由 |
|------|------|------|
| **三进制表示** | 平衡三进制 {⊖,0,⊕} | 天生有符号，截断=向零取整，Setun/ART-9 均采用 |
| **基准 ISA** | T20M (20-trit) 作为 RV32I 信息量等价对照组 | 3²⁰≈3.5×10⁹ ≈ 2³²≈4.3×10⁹，差 23% 在可接受范围 |
| **扩展 ISA** | T27M (27-trit) 作为高精度对比点 | 与 v01 保持连续，标注为"信息量扩展模式" |
| **指令数量** | ~42 条（T20M/T27M 共享核心集） | RV32IM 的 47 条为参考 |
| **寄存器** | T20M: **32×20-trit**；T27M: **32×27-trit**；x0 恒为 0 | 与 RV32I 寄存器数量一致，消除寄存器数量混淆变量 |
| **指令编码** | 15-trit (T20M) / 18-trit (T27M) | 与寄存器宽度对齐；编码格式见 §5.2.1-5.2.2 |

### 5.2 指令集分类

| 类别 | 指令数 | 说明 |
|:----:|:------:|------|
| 算术 | 10 | ADD, SUB, MUL, DIV, MOD, ABS, NEG, INC, DEC, SIGN |
| 逻辑 | 6 | AND, OR, XOR, NOT, NAND, NOR |
| 移位 | 4 | SLL (×3^k), SRL (÷3^k), ROTL, ROTR |
| 比较 | 4 | CMPEQ, CMPLT, CMPLE, CMPNE |
| 分支 | 6 | BEQ, BNE, BLT, BGE, JMP, JAL |
| 访存 | 6 | LD, ST, LDB, STB, PUSH, POP |
| 控制 | 4 | NOP, HALT, TRAP, RTI |
| 其他 | 2 | MOV, SWAP |
| **总计** | **42** | |

**与 RV32IM 的功能等价性**: 每条 T3-RISC 指令映射到 1-3 条 RV32I 指令。例如：
- ABS → {SRAI + XOR + SUB} (3 条 RV32I)
- SIGN → {SLT + NEG + conditional} (2-3 条 RV32I)
- ADD/SUB/MUL → 单条 RV32I 指令

**便利指令说明**: ABS、SIGN、INC、DEC 在 RV32I 中无单条等价指令。这造成 ISA 设计层面的不对等：
T3-RISC 在一个周期内完成某种操作，而 RV32I 需要多条指令（多个周期）。
为控制此偏差：(a) 在结果分析中单独报告这些指令的使用频率和周期贡献；
(b) 对于每个基准，计算"有效指令数"（假设所有便利指令替换为 RV32I 等价序列后的周期数）作为敏感性分析。

#### 5.2.1 T20M 指令编码格式（15-trit）

15-trit 指令 ≈ 23.8 bit，存储为 3 字节（舍入）。指令格式：

**R 型**（寄存器-寄存器）:
```
┌─────┬──────┬──────┬──────┐
│opcode│  rs1 │  rs2 │  rd  │
│ 5 t  │ 5 t  │ 3 t  │ 2 t  │  ← trit 字段
└─────┴──────┴──────┴──────┘
```
- opcode (5 trit): 3⁵=243 种编码，~42 条指令，利用率 17%
- rs1 (5 trit): 可寻址 3⁵=243 个寄存器；实际使用 32 个（低 5 trit 地址）
- rs2 (3 trit): 可寻址 27 个寄存器；仅支持 x0-x26
- rd (2 trit): 可寻址 9 个目标寄存器；仅支持 x0-x7（简化写端口）
- 立即数指令使用 rs2/rd 字段的拼接作为立即数字段

**I 型**（立即数）:
```
┌─────┬──────┬──────────────┐
│opcode│  rs1 │    immediate  │
│ 5 t  │ 5 t  │     5 t      │
└─────┴──────┴──────────────┘
```
- immediate (5 trit): 范围 [-121, 121]（平衡三进制）。对于大立即数使用双指令序列。

**B 型**（分支）:
```
┌─────┬──────┬──────┬──────────┐
│opcode│  rs1 │  rs2 │  offset  │
│ 5 t  │ 5 t  │ 3 t  │  2 t     │
└─────┴──────┴──────┴──────────┘
```
- offset (2 trit): 范围 [-4, 4] 条指令。长距离分支使用 JMP + 相对偏移两指令序列。

**内存存储格式**: 每 15-trit 指令打包为 `ceil(15*log₂3/8) = 3` 字节。取指时 PC 递增 3（字节地址）。

#### 5.2.2 T27M 指令编码格式（18-trit）

18-trit 指令 ≈ 28.5 bit，存储为 4 字节（对齐）。

**R 型**:
```
┌──────┬──────┬──────┬──────┐
│opcode│  rs1 │  rs2 │  rd  │
│ 5 t  │ 5 t  │ 4 t  │ 4 t  │
└──────┴──────┴──────┴──────┘
```
- opcode (5 trit): 与 T20M 兼容
- rs1 (5 trit): 寻址 32 个寄存器
- rs2 (4 trit): 寻址 27 个寄存器（3⁴=81 > 32，有冗余）
- rd (4 trit): 寻址 32 个寄存器

**I 型**:
```
┌──────┬──────┬──────────────┐
│opcode│  rs1 │   immediate   │
│ 5 t  │ 5 t  │     8 t      │
└──────┴──────┴──────────────┘
```
- immediate (8 trit): 范围 [-3280, 3280]。对比 T20M 的 [-121, 121]，范围扩展 27×。

**B 型**:
```
┌──────┬──────┬──────┬──────────┐
│opcode│  rs1 │  rs2 │  offset  │
│ 5 t  │ 5 t  │ 4 t  │  4 t     │
└──────┴──────┴──────┴──────────┘
```
- offset (4 trit): 范围 [-40, 40] 条指令。

**T20M 与 T27M 的关键编码差异**:
| 维度 | T20M | T27M |
|:----|:----:|:----:|
| 指令宽度 | 15 trit (~23.8 bit) | 18 trit (~28.5 bit) |
| 存储占用 | 3 字节 | 4 字节 |
| 立即数范围 | [-121, 121] | [-3280, 3280] |
| 目标寄存器 | x0-x7 (2-trit rd) | x0-x31 (4-trit rd) |
| 分支偏移 | [-4, +4] | [-40, +40] |
| I-cache 效用 | 编码更紧凑，但取指次数更多 | 编码冗余，但单指令能力更强 |

这些差异会在结果分析中被单独讨论。

### 5.3 移位量编码

TSLL/TSRL 指令的移位量使用 **5-trit 无符号子字段**（范围 [0, 242]），编码在指令的立即数字段中。对于 T20M 寄存器宽度 (20-trit)，有效移位范围 [0, 19]；T27M 为 [0, 26]。超出寄存器宽度的移位量定义为 0。立即数移位量使用指令编码中的立即数字段；寄存器移位量使用 rs2 的低 5-trit。

### 5.4 内存桥接

三进制内存采用 **5-trit → 1 byte pack/unpack** 编码：

- 5-trit 组映射到 1 字节：3⁵=243 种状态 ≤ 256 字节状态。采用直接映射表（预先计算）。
- **地址对齐**: 20-trit (4 组) → 4 字节；27-trit (6 组, 舍入) → 6 字节。内存分配器按最大对齐单元 (8 字节) 分配。
- **字节序**: 小端 (little-endian)，与 RV32I 基线一致。
- **非对齐访问**: 不支持非对齐访存——引发 TRAP。
- **溢出检测**: pack 前检查每个 trit 值是否 ∈ {−1,0,1}；unpack 后通过编码表校验 243 种有效状态，无效编码触发 TRAP。

### 5.5 分支比较语义

所有分支指令使用**有符号平衡三进制比较**：
- TBLT: rs1 < rs2（有符号平衡三进制比较：⊖ < 0 < ⊕）
- TBGE: rs1 ≥ rs2
- TBEQ: rs1 = rs2
- TBNE: rs1 ≠ rs2

平衡三进制天然有符号，因此**不支持无符号比较**。在移植需要无符号比较的 C 程序时，编译器/汇编器需对负数输入进行特殊处理。所有基准程序均避免依赖无符号比较语义。

---

## 6. 基准测试套件设计

### 6.1 设计原则（更新）

1. **程序逻辑完全相同**: 每个基准在 RV32I 和 T3-RISC 上使用**相同的算法**和**相同的数据结构**，仅因指令编码/寄存器使用产生差异。
2. **无三进制主场基准**: 移除 Trit-Fib、TDD、Ternary Crypto 等专门为三进制设计的基准。
3. **包括标准基准**: 采用 Embench-IoT 中的代表性程序。
4. **手工汇编统一编译**: 所有基准程序均手工编写为 RV32I 汇编和 T3-RISC 汇编，消除编译器公平性问题。

### 6.2 基准列表（修正版，8 个基准 × 2 组）

#### 组 A: Embench-IoT 衍生

| ID | 名称 | 类别 | 说明 | 代码规模 (RV32I) |
|:--:|:----:|:----:|------|:----------------:|
| B1 | crc32 | 控制/整数 | CRC-32 校验和，位操作密集 | ~200 条指令 |
| B2 | matmult-int | 计算密集 | 16×16 整数矩阵乘法，MAC 负载 | ~150 条指令 |
| B3 | nbody | 浮点模拟 | N-body 问题的整数近似 | ~300 条指令 |
| B4 | st | 状态机 | 状态机/字符串处理，控制密集 | ~250 条指令 |

#### 组 B: 自制等逻辑基准

| ID | 名称 | 类别 | 说明 | 关键指标 |
|:--:|:----:|:----:|------|:--------:|
| B5 | qsort | 控制/访存 | 整数快速排序，分支/内存模式 | 分支预测率、缓存未命中 |
| B6 | fir16 | 信号处理 | 16-tap FIR 滤波器，乘积累加 | MAC 吞吐量 |
| B7 | aes128-ecb | 加密 | AES-128 ECB 模式加密 | S-box lookup 模式 |
| B8 | sha256-block | 加密 | SHA-256 单块处理 | 移位/旋转操作 |

### 6.3 统计方法（v03 修正版）

#### 6.3.1 预注册主端点 (Primary Endpoints)

为避免多重比较膨胀，预注册 ≤3 个 primary endpoints：

| 端点 | 定义 | 推测方向 |
|:----:|------|:--------:|
| **EPR** (能效比) | 二进制功耗 / 三进制功耗（相同程序、相同 α/β 假设） | 方向不定，见 §10 |
| **CDR** (代码密度比) | 二进制程序大小 / 三进制程序大小（字节数） | CDR > 1.0（三进制更紧凑） |
| **执行时间** | C × 1/f（周期数 × 周期时间） | 方向不定 |

仅对 primary endpoints 进行推断统计（Bonferroni α = 0.05/3 = 0.0167）。其余指标（CPI, MR, BP）仅报告描述性统计和效应量，不做显著性检验。

#### 6.3.2 重复次数与方差控制

- **重复次数**: 每条件 **n = 30** 次重复。
- **随机种子控制**: 种子控制以下随机源：(a) DRAM 延迟 ±10% 均匀随机抖动；(b) 缓存初始替换状态（随机填充）；(c) 分支预测器 PHT/BTB 的初始状态。
- **方差成分**: 在结果中报告种子间方差 vs 架构间方差的比例，确保架构效应远大于种子效应。

#### 6.3.3 统计检验

- **主分析**: 配对 t 检验（同一种子下 RV32I vs T20M 配对比较）。配对消除种子间方差，提高检验力。
- **正态性检查**: 对配对差进行 Shapiro-Wilk 检验；若 p < 0.05，备选 Wilcoxon signed-rank 检验。
- **比例指标处理**: 对 MR 和 BP 进行 arcsine 平方根变换（arcsin(√p)），使其满足正态性假设。
- **效应量**: 报告 **Cohen's d**（配对版: mean_diff / sd_diff）和 **95% 置信区间**。
- **多重比较校正**: Bonferroni α = 0.05/3 = 0.0167（仅 primary endpoints）。

#### 6.3.4 伪重复控制

- CDR 是静态测量，不受随机种子影响——不纳入推断统计，仅报告点估计。
- 对于顺序流水线（无调度随机性），DRAM 抖动是主要的方差来源。通过预实验验证方差是否足够大：若 30 次重复的 CV < 0.1%，则增加 DRAM 抖动幅度至 ±20%。

### 6.4 评价指标

| 指标 | 符号 | 定义 |
|:----:|:----:|------|
| 执行周期数 | C | 从取指到 WB 完成的总周期数 |
| 指令数 | I | 动态指令数 |
| CPI | CPI | C / I |
| 代码密度 | D | 程序字节数 / 功能等价函数数 |
| 缓存未命中率 | MR | L1/L2 miss / total access |
| 分支预测率 | BP | correct prediction / total branches |
| **能效比** | **EPR** | 二进制功耗 / 三进制功耗（相同程序） |
| **代码密度比** | **CDR** | 二进制代码大小 / 三进制代码大小 |

---

## 7. 能效模型

### 7.1 模型架构

能效模型包含以下组件：

```
总功耗 = P_alu + P_rf + P_decode + P_fwd + P_cache + P_interconnect + P_clock
```

每个组件的功耗估算如下：

**P_unit = β_unit × (Σ switching_activity × per_op_energy)**

其中 `β_unit` 是该功能单元的能效因子，反映三进制实现相对于二进制的能效比。

### 7.2 功能单元因子（更新版）

| 单元 | 二进制基线门数 | 三进制门数比 α | 三进制能效比 β | 说明 |
|:----:|:-------------:|:--------------:|:--------------:|------|
| ALU (加法器) | 928 T (32b CLA) | ~1.6× [20] | ~1.4× | 三进制行波进位加法器需更多晶体管 |
| ALU (乘法器) | 8,000 T (Booth+Wallace) | ~1.3× [21] | ~1.2× | 三进制 Booth-3 乘法器部分积减少~30% |
| 解码器 | 500 T (47 指令) | ~2.0× | ~1.5× | 三进制逻辑门更复杂，但指令数略少 |
| 寄存器文件 | 1024 bit (32×32) | ~1.8× [9] | ~1.5× | T-SRAM 单元面积 1.5-3× 6T SRAM；另见 §7.4 敏感性分析 |
| 转发逻辑 | 300 T | ~1.5× | ~1.3× | 更多比较器线路 |

### 7.3 互连功耗

互连功耗 = Σ (wire_length × wire_count × activity_factor × C_wire × V² × f)

**关键参数**:

| 架构 | 数据通路宽度 | 双线编码线数（保守） | 单线三电平线数（乐观） |
|:----:|:-----------:|:-------------------:|:---------------------:|
| RV32I | 32-bit | 32 | 32（基线） |
| T20M | 20-trit | 40 **(1.25×)** | 20 **(0.625×)** |
| T27M | 27-trit | 54 **(1.69×)** | 27 **(0.844×)** |

双线编码（每 trit 2 根差分线）在 ≤7nm 节点信号完整性较好，但线数多于二进制。
单线三电平编码（电压 {−V, 0, +V}）理论线数减少至 50-63%，但在 ≤28nm 面临噪声容限挑战：
(a) 三电平压差为 V/2，对工艺偏差更敏感 [25]；
(b) 动态电压缩放使三电平边界固定困难；
(c) 先进节点互连电容耦合使串扰显著增加。

**本实验默认采用双线编码**（保守假设），同时为单线编码提供独立的能效估算作为上限。

#### 7.3.1 短路功耗与漏电流

- **短路功耗**: 三进制电流模门设计的短路电流与二进制 CMOS 不同。引用 Current (1994) [21] 的数据，三进制电流模门的短路功耗约为二进制 CMOS 的 1.2-2.0×。该因子并入 β 因子中。
- **漏电流**: ALU/解码器/转发逻辑的漏电流按晶体管数比例线性缩放；T-SRAM 漏电流单独建模（见 §7.4）。
- **时钟门控效率**: 三进制流水线的寄存器数量与二进制不同，时钟门控效率差异通过有效时钟负载因子建模。

### 7.4 时钟树与存储

- **时钟树**: T20M 的 32×20 trit 寄存器文件等效于 640 个三值存储单元，T27M 的 32×27 trit 等效于 864 个三值存储单元，RV32I 的 32×32 bit 等效于 1024 个二值存储单元。时钟树负载差异通过线性缩放建模。
- **缓存**: 三进制 L1/L2 缓存使用 T-SRAM 单元建模。

**T-SRAM 面积因子敏感性分析**:
| 来源 | 面积因子 | 数据性质 |
|:----|:--------:|:--------|
| Choi et al. (2025) [9] | 2.5× | worst-case corner (SPICE 建模) |
| Vidhyadharan et al. (2021) [28] | 1.8-2.2× | 45nm CNTFET+CMOS 混合 |
| 理论下限 | 1.5× | 理想三电平存储单元 |

本实验在 γ ∈ [1.5, 3.0]（步长 0.25）下做敏感性分析，报告每种假设下的 EPR 值。

考虑到三进制每单元存储 log₂3 ≈ 1.585 bit，等效信息密度 = 1.585/γ：
- γ=1.5 → 1.057 bit/面积（略优于二进制的 1.0）
- γ=2.0 → 0.793 bit/面积
- γ=2.5 → 0.634 bit/面积
- γ=3.0 → 0.528 bit/面积

### 7.5 敏感性分析

本实验对 α 和 β 因子进行扫描：α ∈ [1.0, 3.0], β ∈ [1.0, 3.0]，步长 0.25。在每个 (α, β) 组合下计算 EPR，找出 EPR = 1.0 的交叉线（即三进制与二进制能效相等的边界）。

---

## 8. 远程服务器部署方案

### 8.1 计算资源需求

| 资源 | 需求 | 说明 |
|:----:|:----:|------|
| CPU 核数 | ≥32 核 | 并行运行多个模拟实例 |
| 内存 | ≥64 GB | gem5 模拟每个实例 ~2 GB |
| 存储 | ≥100 GB | 模拟器、基准、输出数据 |
| 操作系统 | Linux (Ubuntu 22.04+) | 与 gem5 兼容 |
| 软件依赖 | g++11+, Python3, gem5, McPAT | |

### 8.2 并行策略

```
32 核 × 3 架构 × 8 基准 × 30 重复
= 7,200 个模拟任务
并行度 × 32 → ~225 批
每批时间 ≈ 1.5 h (含预热)
总时间 ≈ 225 / 32 × 1.5 ≈ 10.5 h（实际因负载不均≈14 h）
```

### 8.3 云平台选择

推荐 **AWS c7i.8xlarge** (32 vCPU, 64 GB RAM, ~$1.36/h 按需)。总成本估算：70 h × $1.36 = ~$95。或使用已有的 GPU 服务器（`<SERVER_IP_REDACTED>`）的 CPU 资源（需确认 ≥16 核可用）。

> 详细部署脚本、Dockerfile、AWS CLI 命令见 [DEPLOY.md](./DEPLOY.md)。

---

## 9. 数据处理与分析方案

### 9.0 可重复性声明

本实验遵循 ACM 可重复性指南（Artifact Available & Artifact Evaluated 标准）：

| 可重复性要素 | 状态 |
|:------------|:----:|
| ISA 规范 | 见 §5.2.1-5.2.2（T20M/T27M 编码格式）|
| 基准汇编代码 | GitHub 仓库开放（`benchmarks/`）|
| 基准输入数据 | 固定种子生成，随仓库发布 |
| 模拟器源码 | GitHub 仓库开放（基于 gem5, 标记版本标签）|
| 编译配置 | CMake + README 说明 |
| 能效模型完整参数 | 在 `power_model/` 中发布（含注释）|
| 随机种子列表 | 种子 1-30 随 `configs/` 发布 |
| 统计分析脚本 | `scripts/analyze_results.py` 发布 |
| 原始数据 | 在 Zenodo 归档（DOI 在论文中提供）|

**承诺**: 在论文投稿前，所有工件（模拟器、基准、分析代码、数据）将在 GitHub 和 Zenodo 上以 MIT 许可发布。

### 9.1 数据流水线

```
模拟输出 (JSON) → 解析器 → 活动统计 → 能效计算 → 统计检验 → 可视化
```

### 9.2 分析步骤

1. **数据清洗**: 剔除模拟未正常完成的运行（TRAP/HALT 过早触发等）。
2. **描述性统计**: 每组条件的均值、标准差、中位数、IQR。
3. **配对 t 检验**: 相同随机种子下 RV32I vs T20M 的配对比较。
4. **效应量**: Cohen's d = (mean_diff) / (pooled_sd)；报告 95% CI。
5. **多重比较校正**: Bonferroni α = 0.05/3 = 0.0167（仅 primary endpoints）。
6. **敏感性分析**: α/β 扫描的 EPR 等高线图。
7. **代码密度分析**: 比较三种 ISA 下同一程序的二进制大小。
8. **诊断图**: 预热收敛图、缓存未命中率分布、分支预测率分布。

### 9.3 分析框架

```
hypothesis: (H0_{metric}) 三进制和二进制在 metric 上无差异
           (H1_{metric}) 三进制在 metric 上显著不同

metrics: IPC, CPI, power, code_size, cache_miss_rate

significance: α = 0.003125 (Bonferroni corrected)

effect size reporting: Cohen's d with 95% CI
```

---

## 10. 预期结果与分析框架

### 10.1 关键假设 (ACH)

| 假设 | 描述 | 先验概率 | 预期间接证据 |
|:----:|------|:--------:|:------------:|
| H1 | 三进制代码密度显著高于二进制 (CDR > 1.2) | 高 (0.8) | 指令数减少 15-30%，ART-9 报告 54% 存储减少 |
| H2 | 三进制 CPI 略低于或等于二进制 (CPI_ratio ≤ 1.05) | 中 (0.6) | 五级流水线的主要瓶颈在访存/分支，进制影响有限 |
| H3 | 三进制在 α < 2.0 时能效高于二进制 (EPR > 1.0) | 低 (0.3) | 门复杂度增加和 T-SRAM 面积劣势可能抵消布线节省 |
| H4 | 三进制在 20-trit 时比 27-trit 更加竞争力 | 中 (0.5) | 20-trit 信息量与 32-bit 更接近，不公平优势减少 |
| H5 | 信号处理负载上三进制优势最明显 | 低 (0.2) | 乘积累加操作在三进制中的门级效率可能更高 |

### 10.2 定量预测（范围性）

- **EPR**: 在 α ∈ [1.2, 1.8] (文献中 CNTFET 典型值 [5,6]) 时，预计 EPR 在 0.75-1.10 区间——**三进制可能略有劣势或相当**。
- **交叉点 α_crossover**: 预计在 1.8-3.5 之间。α < 2.0 时二进制胜出，α > 3.0 时三进制胜出。
- **CDR (代码密度比)**: 预计 T20M 在 1.15-1.35 范围（ART-9 的 9-trit 报告 54% 减少，但 20-trit 寄存器文件抵消部分优势）。
- **CPI 差异**: 预计在 ±5% 以内。

### 10.3 可证伪性声明

上述预测均为**可证伪假设**。若实验结果与预测不符（如 EPR 在 α=1.5 时 > 1.3 或 < 0.5），将按照 Fisher 的"意外发现"原则讨论，并探索可能的解释（如 α/β 因子估计偏差、基准选择偏见、或尚未建模的物理效应）。

---

## 11. 项目时间线与里程碑

### 11.1 阶段划分（修正版）

| 阶段 | 描述 | 估算时间 | 里程碑 |
|:----:|------|:--------:|--------|
| **P0** | 文献调研与框架设计 | 4 周 | 最终版研究提案 + 文献综述 |
| **P1** | 二进制模拟器 (gem5 RV32I 扩展) | 10 周 | 在 Embench 上验证正确性（对标 Spike） |
| **P2** | 三进制 ISA 实现 (T20M + T27M) | 14 周 | 功能验证通过 |
| **P3** | 基准移植与功能验证 | 8 周 | 全部 8 基准在两种模式下正确运行 |
| **P4** | 能效模型实现 | 4 周 | EPR 计算流水线完成 |
| **P5** | 全量实验运行 | 1 周 | 7,200 个模拟任务完成 |
| **P6** | 数据分析与论文撰写 | 6 周 | 初稿完成 |
| **P7** | 开源发布 + 文档 | 2 周 | GitHub 仓库公开 |
| **合计** | | **~49 周 (≈12 月)** | |

### 11.2 风险缓解

| 风险 | 概率 | 影响 | 缓解策略 |
|:----:|:----:|:----:|----------|
| gem5 的三进制 ISA 扩展复杂度过高 | 中 | 高 | 备选方案：功能级模拟 + 分析 IPC 模型 |
| 基准移植耗时超出预期 | 中 | 中 | 优先移植 4 个核心基准，其余后移 |
| 三进制能效模型参数不确定性大 | 高 | 中 | 敏感性分析扫描 α/β 全范围 |
| 服务器资源不足 | 低 | 高 | 使用 AWS 竞价实例降低成本 |
| 三进制模拟速度远慢于预期 | 中 | 中 | 仅对关键路径做周期精确模拟，其余功能级 |

---

## 12. 未来工作

### 12.1 短期扩展

- **三进制编译器**: 开发基于 LLVM 后端的极简 C→T3-RISC 编译器（支持整型子集），替代手工汇编。
- **多核扩展**: TritonSim 支持多核三进制 CPU 模拟。
- **操作系统支持**: 在三级制 CPU 上运行 FreeRTOS 或类似 RTOS。

### 12.2 长期方向

- **RTL 实现**: 基于 Chisel/Verilog 的三进制 CPU RTL 实现，FPGA 验证。
- **CNTFET 物理设计**: 与器件团队合作，在实际 CNTFET 工艺上流片验证。
- **三进制指令集标准化**: 推动 T3-RISC 成为开放三进制 ISA 标准。

---

## 13. 参考文献

### 历史与先驱

[1] Brusentsov, N.P. and Ramil Alvarez, J. (2011). "Ternary Computers: The Setun and the Setun 70." In: *Perspectives on Soviet and Russian Computing*, IFIP AICT 357, pp. 74–80. DOI: 10.1007/978-3-642-22816-2_10

[2] Brusentsov, N.P. "Development of ternary computers at Moscow State University." *Russian Virtual Computer Museum*. https://www.computer-museum.ru/english/setun.htm

[3] Frieder, G., Fong, A., and Chao, C.Y. (1972). "A Balanced Ternary Computer." *SUNY Buffalo, Dept. of Computer Science*, pp. 68–88.

[4] Frieder, G. and Luk, C. (1972). "Ternary computers: part 2: emulation of a ternary computer." *Proc. MICRO 5*, ACM, pp. 68–73. DOI: 10.1145/776378.776393

### 电路与器件

[5] Gaudet, V.C. (2016). "A Survey and Tutorial on Contemporary Aspects of Multiple-Valued Logic and Its Application to Microelectronic Circuits." *IEEE J. Emerg. Sel. Topics Circuits Syst.*, vol. 6, no. 1, pp. 5–12. DOI: 10.1109/JETCAS.2016.2528040

[6] Kim, S. et al. (2020). "A Logic Synthesis Methodology for Low-Power Ternary Logic Circuits." *IEEE Trans. Circuits Syst. I*, vol. 67, no. 9, pp. 3100–3111. DOI: 10.1109/TCSI.2020.2990623

[7] Sarkar, S. et al. (2021). "Ternary Arithmetic Logic Unit Design Utilizing CNTFET and RRAM." *Micromachines*, vol. 12, no. 11, 1288. DOI: 10.3390/mi12111288

[8] Authors from Xiamen University/Singapore (2025). "High-performance ternary logic circuits and neural networks based on carbon nanotube source-gating transistors." *Science Advances*, vol. 11, eadt1909. DOI: 10.1126/sciadv.adt1909

[9] Choi, Y.-E. et al. (2025). "Ultra-low power and 1.5 bit/cell ternary-SRAM stability modeling for always-on applications." *IEICE Electronics Express*, vol. 22, no. 7, 20250042. DOI: 10.1587/elex.22.20250042

[10] Zhu, C. et al. (2017). "Ternary weight networks." *NeurIPS 2017*.

[11] Mohammaden, A. et al. (2022). "CNTFET-Based Ternary Multiply-and-Accumulate Unit." *Electronics*, vol. 11, no. 9, 1455. DOI: 10.3390/electronics11091455

### 三进制 CPU

[12] TheusHen (2025). "Ternary Ibex: MHX Core with Native Ternary Processing." GitHub. https://github.com/TheusHen/ternary-ibex

[13] Engineering Research Associates (1950). *High Speed Computing Devices*. McGraw-Hill. (原始底数经济来源，由 C.B. Tompkins 等人编撰)

[14] Sawels, P. "Revisiting Radix Economy." https://saweis.net/posts/Revisiting-Radix-Economy.html

[15] Kam, D. et al. (2022). "Design and Evaluation Frameworks for Advanced RISC-based Ternary Processor (ART-9)." *DATE 2022*. arXiv:2111.07584

[16] Soppe, S. (2024). "RV32I-to-REBEL: A Translator to Translate and Simulate Binary RISCV RV32I Assembly to Ternary REBEL-6 Assembly." Master's Thesis, University of South-Eastern Norway.

### 开放源码模拟器

[17] jorbDehmel. "Tera: A base-3 CPU simulator." GitHub. https://github.com/jorbDehmel/tera

[18] nirvanasupermind. "Termite: 16-trit balanced ternary RISC VM." GitHub. https://github.com/nirvanasupermind/termite

### 方法与基准

[19] Cao, T. et al. (2023). "QEMU-CAS: A Full-System Cycle-Accurate Simulation Framework based on QEMU." *CARRV 2023*.

[20] Dhande, A.P. and Ingole, V.T. (2005). "Design and Implementation of 2 Bit Ternary ALU Slice." *SETIT 2005*, pp. 1–11.

[21] Current, K.W. (1994). "Current-mode CMOS multiple-valued logic circuits." *IEEE J. Solid-State Circuits*, vol. 29, no. 2, pp. 95–107. DOI: 10.1109/4.272093

[22] Patterson, D. et al. (2019). "Embench: An Evolving Benchmark Suite for Embedded IoT Computers." *RISC-V Workshop*, Zurich. https://www.embench.org/

### 能效与理论

[23] "Generalization of the Landauer Principle for Computing Devices Based on Many-Valued Logic." *Entropy*, 2019.

[24] Li, S. et al. (2009). "McPAT: An integrated power, area, and timing modeling framework." *HPCA 2009*. DOI: 10.1109/HPCA.2009.4798260

[25] "Comparing binary and ternary adders and multipliers." arXiv:1908.07299

[26] Abbasian, E. and Nayeri, M. (2023). "A High-Speed Low-Energy One-Trit Ternary Multiplier Circuit Design in CNTFET Technology." *ECS J. Solid State Sci. Technol.*, vol. 12, 023002.

[27] Chauhan, K. and Bansal, D. (2024). "Low power CNTFET-based ternary multiplier for digital signal processing applications." *Eng. Res. Express*, vol. 6, 015082.

[28] Vidhyadharan, A.S. et al. (2021). "A novel ultra-low-power CNTFET and 45 nm CMOS based ternary SRAM." *Microelectronics Journal*, vol. 112, 105033.

[29] Hayes, B. (2001). "Third Base." *American Scientist*, vol. 89, no. 6, pp. 490–494.

[30] Wolchover, N. (2024). "How Base 3 Computing Beats Binary." *Quanta Magazine*, Aug 2024. https://www.quantamagazine.org/how-base-3-computing-beats-binary-20240809/

[31] SBTCVM. "Simple Balanced Ternary Computer Virtual Machine." GitHub. https://github.com/SBTCVM/SBTCVM-Gen2-9

[32] UEC-HPC-Lab. "CNFET-OCL: Open Source Cell Library for Predictive CNFET Technology." GitHub. https://github.com/uec-hpc-lab/CNFET-OCL

---

## 附录 A: 模拟器代码树

```
TritonSim/
├── CMakeLists.txt
├── README.md
├── src/
│   ├── main.cc                  # 模拟器入口，--isa 参数解析
│   ├── isa/
│   │   ├── rv32i_decoder.cc     # RV32I 指令解码
│   │   ├── t20m_decoder.cc      # T20M 指令解码
│   │   ├── t27m_decoder.cc      # T27M 指令解码
│   │   └── shared_types.h       # TritWord、BitWord 类型
│   ├── alu/
│   │   ├── rv32i_alu.cc         # 二进制 ALU (CLA adder, Booth multiplier)
│   │   ├── ternary_alu.cc       # 三进制 ALU (HTA adder, Booth-3 multiplier)
│   │   └── alu_base.h           # ALU 抽象基类
│   ├── mem/
│   │   ├── memory.h             # 统一内存接口
│   │   └── ternary_bridge.cc    # 5-trit ↔ 1-byte pack/unpack
│   └── util/
│       ├── config_parser.cc     # YAML 配置解析
│       └── stats_collector.cc   # 性能计数器
├── benchmarks/
│   ├── crc32/                   # B1: CRC-32
│   ├── matmult/                 # B2: 矩阵乘法
│   ├── ... (共 8 个基准)
│   └── common/                  # 共享宏和辅助函数
├── power_model/
│   ├── analyze.py               # 能效分析入口
│   ├── gate_library.py          # 门级参数（α/β 因子）
│   └── interconnect.py          # 互连功耗模型
├── scripts/
│   ├── run_experiments.py       # 实验调度器
│   ├── submit_all.sh            # 集群提交脚本
│   └── analyze_results.py       # 统计分析
└── configs/
    ├── baseline.yaml            # 基线微架构参数
    └── sensitivity.yaml         # 敏感性扫描配置
```

---

## 附录 B: 二进制基础（简要）

> 完整版见 [参考文献 13, 19, 24]。本节仅保留对三进制对比实验有关键约束的内容。

### B.1 布尔代数与二进制逻辑

- 布尔代数基本公理：交换律、结合律、分配律、互补律。
- {NAND} 和 {NOR} 均为功能完备集。
- 补码表示：XOR + ADD 统一加减法。

### B.2 二进制 RISC 微架构

- 经典 5 级流水线：IF→ID→EX→MEM→WB。
- 数据冒险：forwarding + stall。
- 控制冒险：分支预测（GShare + BTB）。
- 结构冒险：哈佛结构（分离 I/D cache）。
