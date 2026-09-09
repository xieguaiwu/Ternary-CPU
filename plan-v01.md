# 三进制 vs 二进制 CPU 大规模模拟对比实验：行动方案大纲

**文档版本**: v0.1 — 初稿大纲  
**项目代号**: Ternary-CPU  
**作者**: [待填写]  
**日期**: 2026-06-09  
**状态**: 研究提案初稿

---

## 目录

1. [研究背景与动机](#1-研究背景与动机)
2. [理论基础](#2-理论基础)
3. [模拟器架构设计](#3-模拟器架构设计)
4. [基准测试套件设计](#4-基准测试套件设计)
5. [远程服务器部署方案](#5-远程服务器部署方案)
6. [数据处理与分析方案](#6-数据处理与分析方案)
7. [预期结果与核心区别分析](#7-预期结果与核心区别分析)
8. [参考文献](#8-参考文献)

---

## 1. 研究背景与动机

### 1.1 问题的提出

自香农 1938 年将布尔代数应用于开关电路以来，二进制逻辑主导了数字计算近一个世纪。然而，从信息论角度看，二进制并非最优进制：以 `e ≈ 2.718` 为底的自然进制在理论上具有最高的信息存储效率[1]。三进制（基数为 3）是最接近 `e` 的整数进制，理论上每个三进制位（trit）承载约 1.585 比特的信息，而每个二进制位（bit）承载 1 比特——信息密度提升约 58.5%。

尽管三进制计算机在历史上曾有实践（如苏联 1958 年的 Setun 计算机[2]），但由于成熟的二进制 CMOS 生态和制造工艺的经济惯性，三进制从未进入主流。近年来，三项技术趋势重新点燃了对三进制计算的研究兴趣：

1. **器件层面**: 碳纳米管场效应晶体管 (CNTFET) 和忆阻器 (memristor) 天然支持多值逻辑，使三进制门电路在物理层面成为可能[3]
2. **存储层面**: MLC/TLC/QLC NAND Flash 已在商业上证明了多值存储的经济性——三进制逻辑可直接映射到多值存储单元，绕过二进制编码-解码的开销
3. **架构层面**: 深度学习推理中的低精度量化（三元权重网络, TWN[4]）和近似计算（approximate computing）表明，许多计算任务不需要二进制的"全精度"

**核心研究问题**: 在同等硬件复杂度约束下，三进制 CPU 架构相对于二进制 CPU 在计算吞吐量、能效、代码密度三个维度上是否存在可量化的优势？如果有，优势出现在哪类计算负载上？

### 1.2 现有研究的局限性

当前三进制 CPU 研究存在以下空白：

| 局限 | 说明 |
|------|------|
| 缺乏系统级模拟 | 现有工作多集中在门级电路或单功能单元（如三进制加法器）的仿真，缺少完整的 CPU 流水线、缓存层次、分支预测等微架构层面的对比 |
| 基准测试不足 | 多使用人工微基准（micro-benchmark），缺少在标准基准套件（如 Embench、CoreMark）上的端到端评估 |
| 缺乏公平比较框架 | 三进制和二进制实现常使用不同的工艺、不同的设计方法论，难以归因于"进制差异"本身 |
| 能效分析停留在理论 | 三进制的能效优势通常用"导线数量减少 1/log₂3 ≈ 63%"来论证，缺少包含门级开关活动、互连功耗、时钟树的系统级功耗估计 |

### 1.3 本研究的贡献

本研究提出**等复杂度约束下的三进制-二进制 CPU 对比实验框架**，核心贡献如下：

1. **T3-RISC ISA 规范**: 设计一套与 RISC-V RV32I 复杂度可比（相近指令数、相近寻址模式、相近寄存器文件大小）的平衡三进制指令集架构，消除"ISA 复杂度差异"这一混淆变量
2. **双模模拟器 TritonSim**: 实现一个统一的 C++ 周期精确模拟器，共享相同的内存子系统、分支预测器和流水线微架构参数，仅 CPU 核心的数据通路和功能单元因进制不同而不同——确保比较的**唯一变量是进制**
3. **14 项基准测试套件**: 覆盖整数计算、控制密集、内存密集、信号处理、加密等 5 类负载，每类包含 2-3 个测试程序
4. **系统级能效模型**: 基于门级切换活动统计和 McPAT 类功耗模型的能效估算，而非简单的"导线数/引脚数"理论推算

### 1.4 范围与假设

- **仿真抽象层次**: 微架构级（cycle-accurate），非 RTL 级、非功能级
- **进制约束**: 三进制采用平衡三进制（balanced ternary, 数字集 {T, 0, 1} 或 {-1, 0, +1}），不研究非平衡三进制
- **硬件约束**: 假设理想的三进制逻辑门（Ternary NAND/NOR/Inverter）可用，不考虑具体器件物理实现（CNTFET vs 忆阻器 vs CMOS 多阈值逻辑），但通过门复杂度因子对不同实现方案做敏感性分析
- **不研究**: 编译器优化、操作系统支持、多核/并行架构——聚焦单核标量 CPU 的微架构对比

---

## 2. 理论基础

### 2.1 二进制计算基础

#### 2.1.1 布尔代数与二进制逻辑

- 布尔代数基本公理（交换律、结合律、分配律、互补律）
- 二进制逻辑门完备集：{NAND}、{NOR} 均可实现全部 16 种布尔函数
- 二进制数制：原码、反码、补码表示；补码加减法统一性
- 二进制乘法：Booth 算法、Wallace 树

#### 2.1.2 二进制 RISC 微架构基础

- 经典五级流水线：IF → ID → EX → MEM → WB
- 数据冒险与前推（forwarding）
- 控制冒险与分支预测（GShare、TAGE）
- 缓存层次：L1I/L1D（哈佛架构）→ L2（统一）→ 主存
- 虚拟内存与 TLB

### 2.2 平衡三进制理论基础

#### 2.2.1 平衡三进制数制

- **数字集**: `{-1, 0, +1}`，常记作 `{T, 0, 1}` 或 `{1̄, 0, 1}`
- **表示范围**: `n` trit 可表示 `-(3ⁿ - 1)/2` 到 `+(3ⁿ - 1)/2` 的整数
  - 例如 27 trit: 范围 [-(3²⁷-1)/2, +(3²⁷-1)/2] ≈ [-3.81×10¹², +3.81×10¹²]
- **关键性质**:
  - **符号内嵌**: 最高非零 trit 的符号即数的符号——无需单独的符号位
  - **取负即取反**: `-x` = 将所有 trit 取反（T↔1, 0 不变）——比二进制补码取反加一更简洁
  - **舍入即截断**: 平衡三进制中截断等价于四舍五入——这是数值计算中的独特优势[5]
  - **唯一零表示**: 全零即零，无"负零"问题

#### 2.2.2 三进制逻辑代数

- **三值逻辑完备算子**:
  - 一元算子：STI（标准三进制反相器, Standard Ternary Inverter）、PTI（正三进制反相器）、NTI（负三进制反相器）、恒等、旋转
  - 二元算子：Ternary MIN (T-MIN)、Ternary MAX (T-MAX)、Ternary NAND (T-NAND)、Ternary NOR (T-NOR)
- **完备性定理**: {T-NAND} 或 {T-NOR} 单独可生成全部 3⁹ = 19,683 种二元三值函数（类比二进制 NAND 的完备性）
- **基本运算的平衡三进制实现**:
  - **加法器**: 半加器 (Half-Trit-Adder, HTA) 的进位规则——输入 A,B ∈ {T,0,1}，输出 Sum, Carry ∈ {T,0,1}
  - **乘法器**: 平衡三进制乘法表为完全对称的 3×3 矩阵，乘积累加 (MAC) 单元
  - **比较器**: 利用符号内嵌性质直接比较

#### 2.2.3 三进制与二进制的理论比较

| 维度 | 二进制 (基数为2) | 平衡三进制 (基数为3) | 比例 |
|------|:-----------------:|:---------------------:|:----:|
| 每位信息量 | 1 bit | log₂3 ≈ 1.585 bit | 1.585× |
| n 位可表示范围 | [0, 2ⁿ-1] (无符号) | [-(3ⁿ-1)/2, +(3ⁿ-1)/2] | ~1.5× 宽度 |
| 等价信息量所需位数 | n bit | n / log₂3 ≈ 0.631n trit | 0.631× |
| 取负操作 | 取反+1 (补码) | 逐位取反 (T↔1) | O(1) vs O(n)(进位链) |
| 舍入行为 | 截断≠四舍五入 | 截断=四舍五入 | 定性优势 |
| 零表示数 | 2 (原码/反码有+0,-0) | 1 (唯一零) | |
| 加法进位链长度 | 平均 n/2 | 平均 — 需分析 | 待定量 |
| 对称性 | 非对称（补码表示下负数范围比正数多1） | 完全对称 | 定量优势 |

### 2.3 三进制 CPU 微架构特殊考量

#### 2.3.1 数据通路差异

- **寄存器文件**: 每个寄存器宽度为 27 trit (≈42.8 bit 信息量) 或 81 trit (≈128.4 bit)——选择 27 trit 可与 RV32I 的 32-bit 寄存器做最直接的复杂度比较
- **ALU**: 三进制 ALU 需要实现 T-ADD、T-SUB、T-MUL、T-MIN、T-MAX、T-CMP、T-SHIFT（三进制移位 ≈ 逻辑操作 ×3^k），门数显著多于二进制 ALU
- **前推路径**: 三进制操作数宽度为 27 trit，物理连线数约为二进制 32 bit 的 27/32 = 84%（如果每 trit 用 2 根线编码），但每 trit 的状态编码需要更复杂的接收电路

#### 2.3.2 指令编码三进制化

- **固定长度编码**: 类比 RISC-V 的 32-bit 固定长度指令，T3-RISC 采用 9-trit (≈14.3 bit) 或 18-trit (≈28.5 bit) 固定长度指令
- **指令密度**: 18-trit 指令 ≈ 28.5 bit 信息量，略低于 32-bit，但可能容纳与 RV32I 相近的指令种类和操作数宽度

#### 2.3.3 存储接口

- **内存模型**: 物理内存仍按字节寻址（保持与现有 DRAM 的兼容性），但 CPU 内部以 trit 为基本操作单位
- **三进制-二进制转换层**: Load/Store 单元需要 pack/unpack 逻辑，将内存中的二进制数据转换为寄存器的平衡三进制表示，这一开销须计入模拟

---

## 3. 模拟器架构设计

### 3.1 总体设计原则

#### 3.1.1 设计哲学

> **唯一变量原则 (Single Variable Principle)**  
> 三进制和二进制模拟实例之间，仅 CPU 核心的数据通路和功能单元因进制不同而不同。所有其他微架构组件——缓存层次、分支预测器、TLB、内存控制器、互连网络——共享完全相同的参数化实现。

#### 3.1.2 技术选型

| 考虑因素 | 选择 | 理由 |
|----------|------|------|
| **实现语言** | C++17 | 性能关键路径（cycle-accurate 模拟需要高吞吐），丰富的模板元编程能力用于参数化不同进制组件 |
| **构建系统** | CMake 3.20+ | 跨平台，广泛支持 |
| **测试框架** | Google Test | C++ 生态标准 |
| **序列化/配置** | JSON (nlohmann/json) | 人可读的配置文件，便于实验管理 |
| **输出/日志** | spdlog + CSV | 结构化性能计数器输出 |
| **Python 绑定** | pybind11 (可选) | 便于数据分析脚本直接调用模拟器 |

#### 3.1.3 不使用 Rust/Python 的理由

- **Python**: 纯 Python 的 cycle-accurate 模拟器太慢（~100 KHz 模拟速度），14 个基准 × 2 种架构 × 统计采样需要 ~10¹² 指令模拟，Python 不可行
- **Rust**: 在安全性上有优势，但当前计算机体系结构模拟器生态（gem5、SST、zsim）几乎全部基于 C++，Rust 版本缺少成熟的内存一致性模型、缓存一致性协议等参考实现。可考虑在实验后期将性能关键模块移植到 Rust 以验证正确性

### 3.2 模拟器整体架构

```
┌─────────────────────────────────────────────────────────────┐
│                    TritonSim 顶层架构                         │
├─────────────────────────────────────────────────────────────┤
│  ┌─────────────┐  ┌─────────────┐  ┌─────────────────────┐  │
│  │  Binary Mode │  │ Ternary Mode│  │   Analysis Tools    │  │
│  │  (RISC-V    │  │ (T3-RISC   │  │   (Python bindings) │  │
│  │   RV32IM)   │  │  T27M)      │  │                     │  │
│  └──────┬──────┘  └──────┬──────┘  └─────────────────────┘  │
│         │                │                                   │
│  ┌──────┴────────────────┴──────┐                           │
│  │     Shared Microarchitecture  │                           │
│  │  ┌──────────┐ ┌────────────┐ │                           │
│  │  │  Cache   │ │   Branch   │ │                           │
│  │  │ Hierarchy│ │  Predictor │ │                           │
│  │  ├──────────┤ ├────────────┤ │                           │
│  │  │   TLB    │ │  Pipeline  │ │                           │
│  │  │          │ │ Controller │ │                           │
│  │  ├──────────┤ ├────────────┤ │                           │
│  │  │  Memory  │ │ Interrupt  │ │                           │
│  │  │ Controller│ │ Controller │ │                           │
│  │  └──────────┘ └────────────┘ │                           │
│  └──────────────────────────────┘                           │
│  ┌──────────────────────────────────────────────────────┐   │
│  │              Plugin Core Interface                     │   │
│  │  virtual trit_t execute(binary_op_t) = 0;             │   │
│  │  virtual void forward(reg_t, reg_t) = 0;              │   │
│  └──────────────────────────────────────────────────────┘   │
└─────────────────────────────────────────────────────────────┘
```

### 3.3 模块详细设计

#### 3.3.1 核心抽象层 (`src/core/`)

```cpp
// 三进制数据类型模板
template<unsigned NumTrits>
class TritWord {
    // 内部存储: 每 trit 用 2 bit 编码 (T=10, 0=00, 1=01) 或 packed 5 trit/byte
    std::array<uint8_t, (NumTrits * 2 + 7) / 8> storage;
public:
    // 算术运算
    TritWord operator+(const TritWord&) const;
    TritWord operator-() const;  // 取反即取负
    TritWord operator*(const TritWord&) const;  // 逐 trit 乘法
    
    // 三值逻辑
    TritWord t_and(const TritWord&) const;
    TritWord t_or(const TritWord&) const;
    TritWord t_nand(const TritWord&) const;
    
    // 转换
    int64_t to_int() const;
    static TritWord from_int(int64_t);
};

// 核心抽象接口
class ICorePlugin {
public:
    virtual ~ICorePlugin() = default;
    
    // 指令执行
    virtual void execute(const DecodedInst& inst) = 0;
    
    // 寄存器文件访问
    virtual uint64_t read_gpr(unsigned idx) const = 0;  // 统一用 uint64 接口
    virtual void write_gpr(unsigned idx, uint64_t val) = 0;
    
    // 性能计数器
    virtual const CoreCounters& counters() const = 0;
    
    // 配置
    virtual std::string isa_name() const = 0;
    virtual unsigned word_width_info_bits() const = 0;  // 等效信息比特数
};
```

#### 3.3.2 二进制核心插件 (`src/core/binary/`)

- **ISA**: RISC-V RV32IM (Integer + Multiply)，约 47 条基础指令
- **寄存器**: 32 个 32-bit 通用寄存器 (x0-x31)
- **ALU**: 标准二进制 ALU (ADD, SUB, AND, OR, XOR, SLL, SRL, SRA, MUL, MULH, DIV)
- **指令解码**: RISC-V 标准编码格式 (R/I/S/B/U/J)
- **系统寄存器**: CSR (Control and Status Registers) 的 RISC-V 子集
- **参考实现**: 基于 Spike (riscv-isa-sim) 的 decode/execute 逻辑精简版

#### 3.3.3 三进制核心插件 (`src/core/ternary/`)

**3.3.3.1 T3-RISC ISA 规范 (T27M 变体)**

| 属性 | 值 |
|------|-----|
| 指令长度 | 18 trit (≈28.5 bit 信息量) |
| 地址空间 | 32-bit 字节寻址（与二进制兼容） |
| 通用寄存器 | 27 个 (编号 0-26，r0 恒为 T...T 即全零，r1 恒为 1...1) |
| 寄存器宽度 | 27 trit |
| 指令格式 | 4 种: R 型 (3寄存器), I 型 (2寄存器+立即数), S 型 (存储), B 型 (分支) |
| 基本指令数 | 约 42 条 (与 RV32IM 的 47 条可比) |

**T3-RISC 指令集 (子集)**

| 类别 | 指令 | 语义 |
|------|------|------|
| **算术** | TADD rd, rs1, rs2 | rd = rs1 + rs2 (平衡三进制加法) |
| | TSUB rd, rs1, rs2 | rd = rs1 - rs2 |
| | TMUL rd, rs1, rs2 | rd = rs1 * rs2 (低 27 trit) |
| | TMULH rd, rs1, rs2 | rd = rs1 * rs2 (高 27 trit) |
| | TNEG rd, rs1 | rd = -rs1 (逐 trit 取反) |
| | TABS rd, rs1 | rd = |rs1| (三进制绝对值) |
| **逻辑** | TMAND rd, rs1, rs2 | rd = rs1 T-AND rs2 |
| | TMOR rd, rs1, rs2 | rd = rs1 T-OR rs2 |
| | TMNAND rd, rs1, rs2 | rd = rs1 T-NAND rs2 |
| | TMIN rd, rs1, rs2 | rd = min(rs1, rs2) |
| | TMAX rd, rs1, rs2 | rd = max(rs1, rs2) |
| **移位** | TSLL rd, rs1, rs2 | rd = rs1 × 3^rs2 (左移) |
| | TSRL rd, rs1, rs2 | rd = rs1 / 3^rs2 (右移, 截断) |
| **访存** | TLD rd, imm(rs1) | rd = Mem[rs1 + imm] (27-trit 加载) |
| | TST rs2, imm(rs1) | Mem[rs1 + imm] = rs2 |
| **分支** | TBEQ rs1, rs2, imm | if rs1 == rs2: PC += imm |
| | TBNE rs1, rs2, imm | if rs1 != rs2: PC += imm |
| | TBLT rs1, rs2, imm | if rs1 < rs2: PC += imm |
| | TBGE rs1, rs2, imm | if rs1 >= rs2: PC += imm |
| **立即数** | TADDI rd, rs1, imm | rd = rs1 + sign_ext(imm) |
| | TMANDI rd, rs1, imm | rd = rs1 T-AND sign_ext(imm) |

**3.3.3.2 指令编码格式**

```
R-type (18 trit):
┌─────┬──────┬──────┬──────┬──────┬─────┐
│opcode│  rd  │ rs1  │ rs2  │funct3│funct│
│ 5    │  3   │  3   │  3   │  3   │  1  │
└─────┴──────┴──────┴──────┴──────┴─────┘

I-type (18 trit):
┌─────┬──────┬──────┬───────────┬─────┐
│opcode│  rd  │ rs1  │   imm9    │funct│
│ 5    │  3   │  3   │     9     │  1  │
└─────┴──────┴──────┴───────────┴─────┘

S-type (18 trit):
┌─────┬──────┬──────┬───────────┬─────┐
│opcode│ rs2  │ rs1  │   imm9    │funct│
│ 5    │  3   │  3   │     9     │  1  │
└─────┴──────┴──────┴───────────┴─────┘

B-type (18 trit):
┌─────┬──────┬──────┬───────────┬─────┐
│opcode│ rs1  │ rs2  │   imm9    │funct│
│ 5    │  3   │  3   │     9     │  1  │
└─────┴──────┴──────┴───────────┴─────┘
```

**3.3.3.3 三进制 ALU 设计**

- **加法器**: 行波进位三进制加法器（HTA 链）——作为基线；可选前瞻进位 (carry-lookahead) 三进制加法器
- **乘法器**: 平衡三进制 Booth-3 编码（每 2 trit 产生一个部分积，比二进制 Booth-2 每 2 bit 一个部分积更高效）
- **移位器**: 三进制桶形移位器（每移位 1 trit 等价于 ×3 或 /3）

#### 3.3.4 共享微架构组件 (`src/microarch/`)

| 组件 | 配置参数 | 默认值 |
|------|----------|--------|
| **L1 I-Cache** | 大小/相联度/块大小 | 16 KiB / 4-way / 64 B |
| **L1 D-Cache** | 大小/相联度/块大小 | 16 KiB / 4-way / 64 B |
| **L2 Unified Cache** | 大小/相联度/块大小 | 256 KiB / 8-way / 64 B |
| **分支预测器** | 类型/大小 | GShare / 2048-entry PHT, 10-bit 全局历史 |
| **BTB** | 大小/相联度 | 256-entry / 4-way |
| **RAS** | 深度 | 8-entry Return Address Stack |
| **TLB L1-I** | 大小/相联度 | 32-entry / fully-assoc |
| **TLB L1-D** | 大小/相联度 | 32-entry / fully-assoc |
| **内存延迟** | 固定延迟模型 | L1: 1 cycle, L2: 10 cycles, DRAM: 50 cycles |

#### 3.3.5 流水线模型

采用经典五级流水线，但参数化数据通路宽度和控制信号：

```
IF (取指) → ID (译码) → EX (执行) → MEM (访存) → WB (写回)
```

- **IF 阶段**: 从 L1I 取指令。三进制模式取 18-trit (4 B 对齐)，二进制模式取 32-bit (4 B 对齐)——二者取指带宽等效
- **ID 阶段**: 译码 + 寄存器读取。三进制寄存器文件为 27×27 trit (≈ 27×43 bit = 1161 bit)，二进制为 32×32 bit = 1024 bit——存储开销可比
- **EX 阶段**: ALU 计算 + 地址计算。关键路径延时通过门级数建模——三进制加法器的门级数设为二进制加法器的 `α` 倍，`α` 作为一个关键的敏感性分析参数（默认 α=1.5 到 3.0）
- **MEM 阶段**: 数据缓存访问。三进制模式下需要 pack/unpack，增加 1 个周期的固定惩罚
- **WB 阶段**: 结果写回寄存器文件

#### 3.3.6 三进制-二进制内存接口

```
┌──────────────────────────────────────┐
│          Ternary Memory Bridge        │
│                                       │
│  Store: TritWord(27) → bytes(6)      │
│         (每 5 trit 编码为 1 字节)      │
│                                       │
│  Load:  bytes(6) → TritWord(27)      │
│         (解包 + 溢出处理)              │
│                                       │
│  额外延迟: +1 cycle (固定)            │
│  额外面积: ~200 门 (编码/解码逻辑)     │
└──────────────────────────────────────┘
```

### 3.4 模拟器验证策略

#### 3.4.1 单元测试

- TritWord 算术运算：穷举 3⁶ = 729 种组合验证加法/乘法正确性
- ALU 操作：每个指令的随机测试 (10⁶ 组随机输入) + 边界测试
- 指令解码：所有合法编码的 round-trip 测试 (编码→解码→编码)

#### 3.4.2 集成测试

- **交叉验证 (Cross-validation)**: 编写 C 语言微基准程序，分别编译为 RISC-V 和 T3-RISC 汇编（手工编写或简单编译器），在两个模拟器上运行，验证最终内存状态一致
- **Spike 对标**: 二进制模式下与 Spike (riscv-isa-sim) 运行相同 RISC-V 二进制，逐条比对寄存器状态和内存访问——确保二进制模式正确性达到参考实现水平

#### 3.4.3 性能模型校准

- **二进制模式校准**: 将二进制模式的 CPI 与公开的 RISC-V 微架构数据（如 SiFive E31/E76, PULP RI5CY）对比校准
- **三进制模式**: 在二进制模式校准完成后，将相同流水线参数应用于三进制核心，确保比较公平

---

## 4. 基准测试套件设计

### 4.1 设计原则

1. **负载多样性**: 覆盖整数计算、控制密集、内存密集、信号处理、密码学五类负载
2. **可移植性**: 所有基准程序用 C 语言编写，通过不同的编译目标（RISC-V GCC vs 手工 T3-RISC 汇编或简单三进制 C 编译器）生成两种架构的可执行文件
3. **可重复性**: 每个基准程序配套固定的输入数据集和验证逻辑（checksum 或逐字节比对）
4. **统计显著性**: 每个基准程序在足够长的模拟窗口内运行（≥10⁸ 条动态指令），以消除模拟器预热和缓存冷启动效应

### 4.2 基准测试列表

#### 4.2.1 类别 A: 整数计算密集型 (Integer Compute)

| 编号 | 名称 | 描述 | 关键指标 | 期望的三进制优势 |
|------|------|------|----------|:----------------:|
| B1 | **Dhrystone** | 经典整数性能基准，含字符串操作、数组访问、指针追逐 | DMIPS/MHz | 三进制取负操作 O(1) 可能加速某些比较逻辑 |
| B2 | **CoreMark** | 现代嵌入式 CPU 基准：列表处理、矩阵操作、状态机、CRC | CoreMark/MHz | 平衡三进制的对称性可能简化状态机编码 |
| B3 | **Trit-Fib** | 递推计算大斐波那契数（n=10⁶），使用平衡三进制大整数 | 执行时间 | **高**: 平衡三进制大整数算法天然更简洁，取负无需进位传播，乘法表更密集 |

#### 4.2.2 类别 B: 控制密集型 (Control-Intensive)

| 编号 | 名称 | 描述 | 关键指标 | 期望的三进制优势 |
|------|------|------|----------|:----------------:|
| B4 | **QuickSort** | 100K 随机整数排序 | IPC, 分支误预测率 | 中立——排序的分支模式与进制无关 |
| B5 | **Binary Search Tree** | 10⁶ 次插入/查找/删除操作 | IPC, 缓存未命中率 | 中立——数据结构算法不依赖进制 |
| B6 | **Ternary Decision Diagram** | 三值决策图的构建与操作 (TDD)，类比 BDD | 执行时间 | **高**: TDD 是 BDD 的三进制泛化，在表示某些函数时比 BDD 更紧凑（节点数减少） |

#### 4.2.3 类别 C: 内存密集型 (Memory-Intensive)

| 编号 | 名称 | 描述 | 关键指标 | 期望的三进制优势 |
|------|------|------|----------|:----------------:|
| B7 | **STREAM** | 经典内存带宽基准：Copy, Scale, Add, Triad | 有效带宽 (GB/s) | 中立——带宽受限于 DRAM，非 CPU 数据通路 |
| B8 | **RandomAccess (GUPS)** | 随机内存访问延迟测试 | GUP/s (Giga Updates/s) | 轻微劣势（pack/unpack 开销） |

#### 4.2.4 类别 D: 信号处理 (Signal Processing)

| 编号 | 名称 | 描述 | 关键指标 | 期望的三进制优势 |
|------|------|------|----------|:----------------:|
| B9 | **FIR Filter** | 256-tap 有限脉冲响应滤波器 | 执行时间 | **高**: 平衡三进制乘法表对称性 + 舍入=截断性质可减少量化误差 |
| B10 | **FFT (1024-pt)** | 基-2/基-3 混合 FFT 实现 | 执行时间, SNR | **高**: 基-3 FFT 步骤天然映射到三进制移位 (×3^k)；舍入即截断减少累积误差 |
| B11 | **DCT (8×8)** | 离散余弦变换 (JPEG 核心) | 执行时间, PSNR | 中等——DCT 系数在平衡三进制下可能有更好的动态范围分布 |

#### 4.2.5 类别 E: 安全与密码学 (Security/Crypto)

| 编号 | 名称 | 描述 | 关键指标 | 期望的三进制优势 |
|------|------|------|----------|:----------------:|
| B12 | **AES-128** | 高级加密标准，128-bit 密钥 | 加密吞吐量 (Mbps) | 未知——AES 基于 GF(2⁸)，三进制无天然优势，但 S-Box 查找逻辑可能不同 |
| B13 | **SHA-256** | 安全哈希算法 | 哈希吞吐量 (Mbps) | 未知——SHA-256 核心操作为二进制位操作，三进制访存开销可能拖累 |
| B14 | **Ternary Crypto Kernel** | 利用平衡三进制性质的自定义轻量级加密内核（三进制一次一密变体） | 吞吐量, 安全性分析 | **高**: 这是"主场"测试——三进制对称性和取反操作可能产生更优雅的密码结构 |

### 4.3 性能指标体系

#### 4.3.1 一级指标 (直接测量)

| 指标 | 符号 | 定义 | 单位 |
|------|------|------|------|
| **每周期指令数** | IPC | `total_insts_retired / total_cycles` | 无量纲 |
| **执行时间** | T_exec | `总周期数 / 时钟频率` | 秒 (在固定频率下等价于总周期数) |
| **总动态指令数** | I_dyn | 模拟期间退役的指令总数 | 条 |
| **分支误预测率** | MPKI | 每千条指令的分支误预测次数 | 次/千条 |
| **L1 D-Cache 未命中率** | L1D_miss | `L1D_misses / L1D_accesses` | % |
| **L2 Cache 未命中率** | L2_miss | `L2_misses / L2_accesses` | % |

#### 4.3.2 二级指标 (派生计算)

| 指标 | 符号 | 定义 |
|------|------|------|
| **信息吞吐量** | TP_info | `(信息比特数) / T_exec`，其中信息比特数=每条指令的等效比特操作量 |
| **代码密度** | CD | `静态指令字节数 / 程序功能单元数` |
| **每信息比特能耗** | E_bit | `总能耗 / 总处理信息比特数` (见 §4.4) |
| **等效性能比** | EPR | `T_exec_ternary / T_exec_binary`，<1 表示三进制更快 |
| **效率因子** | EF | `TP_info × 能效 / 门复杂度`，综合衡量架构效率 |

#### 4.3.3 统计汇总方法

- 每个基准程序运行 5 次（每次使用不同的随机种子以改变缓存初始状态和分支预测器状态）
- 报告均值 ± 95% 置信区间
- 使用 Wilcoxon 秩和检验判断三进制-二进制性能差异的统计显著性（显著性水平 α=0.05）

### 4.4 能效估算模型

由于模拟器不执行门级仿真，功耗通过**活动因子法 (Activity Factor Method)** 估算：

```
P_total = P_dynamic + P_static

P_dynamic = Σ (C_load_i × V² × f × α_i)
          = Σ (gate_count_i × E_gate × α_i)

P_static  = Σ (gate_count_i × I_leak_i × V)
```

**估算流程**:
1. 统计每类功能单元（ALU、寄存器文件、缓存、分支预测器、解码器）的门数和每周期切换活动
2. 二进制门级能效参考值：采用 28nm CMOS 工艺的公开数据 (E_gate_binary ≈ 0.5 fJ/gate/switch)
3. 三进制门级能效：设定为 E_gate_binary 的 `β` 倍，`β` ∈ {0.5, 1.0, 2.0, 3.0} 对应不同物理实现假设（CNTFET 更高效、CMOS 多阈值等效、CMOS 多阈值低效）
4. 活动因子 α 从模拟器微架构事件的计数器直接获取（如 ALU 每周期是否活跃、寄存器文件读写端口数等）

---

## 5. 远程服务器部署方案

### 5.1 计算需求估算

#### 5.1.1 模拟规模

| 参数 | 值 |
|------|-----|
| 基准程序数 | 14 |
| 架构变体数 | 2 (Binary + Ternary) |
| 配置变体数 | 3 (不同 α 和 β 参数组合) |
| 每基准-配置-架构的运行次数 | 5 (统计重复) |
| **总实验数** | 14 × 2 × 3 × 5 = **420** |
| 每实验模拟指令数 (target) | ≥10⁸ 条 |
| 总模拟指令数 | ≥4.2 × 10¹⁰ 条 |

#### 5.1.2 模拟器性能估算

- 假设 cycle-accurate C++ 模拟器 (优化: -O3, 单线程) 的模拟速度约为 0.5-2 MIPS (百万条模拟指令/秒)，取决于微架构复杂度
- 取保守估计 1 MIPS
- 总模拟时间 = 4.2×10¹⁰ / 10⁶ = 42,000 秒 ≈ **11.7 小时** (单核)
- 使用 32 核并行化 → 约 **22 分钟** (考虑并行效率 90%)

#### 5.1.3 推荐服务器配置

| 组件 | 最低配置 | 推荐配置 |
|------|----------|----------|
| CPU 核心 | 16 核 | 32-64 核 (AMD EPYC / Intel Xeon) |
| 内存 | 32 GB | 64 GB (多实例并行需要) |
| 存储 | 100 GB SSD | 500 GB NVMe (模拟 trace 文件) |
| 网络 | 100 Mbps | 1 Gbps |
| 操作系统 | Ubuntu 22.04 LTS | Ubuntu 22.04 LTS |

### 5.2 部署方案对比

#### 方案 A: 自有物理服务器

| 优势 | 劣势 |
|------|------|
| 无按需费用，长期成本最低 | 需前期硬件投入 |
| 完全控制硬件环境 | 维护管理开销 |
| 无数据传输费用 | 扩展性有限 |

**适用场景**: 团队已有可用的高性能服务器 (如 `<SERVER_IP_REDACTED>` 类 GPU 服务器也可复用其 CPU 资源)

**部署步骤**:
1. SSH 连接到服务器
2. 安装依赖: `apt install build-essential cmake g++-12 python3 python3-pip`
3. 克隆项目: `git clone <repo> ~/Ternary-CPU`
4. 构建模拟器: `cd ~/Ternary-CPU && mkdir build && cd build && cmake .. -DCMAKE_BUILD_TYPE=Release && make -j$(nproc)`
5. 运行基准测试: `python3 scripts/run_experiments.py --config config/server.json`

#### 方案 B: AWS EC2

| 实例类型 | vCPU | 内存 | 按需价格 | 推荐场景 |
|----------|------|------|----------|----------|
| **c7i.8xlarge** | 32 | 64 GB | ~$1.45/h | **推荐** — 计算优化 |
| c7i.16xlarge | 64 | 128 GB | ~$2.90/h | 大规模并行 |
| m7i.8xlarge | 32 | 128 GB | ~$1.60/h | 内存密集型配置需要 |

**总费用估算**: c7i.8xlarge × 1 小时 ≈ **$1.45** (模拟时间 < 1 小时)；含数据传输和存储 < $5

**AWS 部署脚本** (`scripts/deploy_aws.sh`):
```bash
#!/bin/bash
# 1. 创建 EC2 实例
aws ec2 run-instances \
    --image-id ami-0c7217cddeea2555b \
    --instance-type c7i.8xlarge \
    --key-name ternary-cpu-key \
    --security-group-ids sg-xxxxx \
    --block-device-mappings "[{\"DeviceName\":\"/dev/sda1\",\"Ebs\":{\"VolumeSize\":200}}]"

# 2. 等待实例就绪 + 获取 IP
# 3. SCP 上传源码和基准程序
# 4. SSH 执行构建和测试
# 5. SCP 下载结果
# 6. 终止实例
```

#### 方案 C: Azure / Google Cloud / 阿里云

与 AWS 类似，推荐实例：
- **Azure**: Standard_D32s_v5 (32 vCPU, 128 GB)
- **GCP**: c2-standard-30 (30 vCPU, 120 GB)
- **阿里云**: ecs.c7.8xlarge (32 vCPU, 64 GB)

**推荐**: 优先选择团队已有账号或优惠的云平台。三者在性能上无显著差异（均为 x86 平台）。

### 5.3 自动化实验流水线

```
┌──────────────┐    ┌──────────────┐    ┌──────────────┐    ┌──────────────┐
│  构建 Docker │───▶│  推送镜像到  │───▶│  云实例自动  │───▶│  结果自动    │
│  镜像        │    │  容器仓库    │    │  拉取+运行   │    │  回传+清理   │
└──────────────┘    └──────────────┘    └──────────────┘    └──────────────┘
```

**Dockerfile 核心内容**:
```dockerfile
FROM ubuntu:22.04
RUN apt-get update && apt-get install -y \
    build-essential cmake g++-12 python3 python3-pip \
    git vim htop
WORKDIR /workspace/Ternary-CPU
COPY . .
RUN mkdir build && cd build && cmake .. -DCMAKE_BUILD_TYPE=Release && make -j
ENTRYPOINT ["python3", "scripts/run_experiments.py"]
```

### 5.4 实验配置管理

使用 JSON 配置文件 (`config/experiment_v1.json`) 声明所有实验参数的组合：

```json
{
  "experiment": {
    "name": "ternary_vs_binary_v1",
    "description": "Baseline comparison: T3-RISC vs RISC-V RV32IM",
    "seed": 42
  },
  "architectures": [
    {"name": "RISC-V RV32IM", "plugin": "binary_rv32im", "word_width": 32},
    {"name": "T3-RISC T27M",  "plugin": "ternary_t27m",  "word_width": 27}
  ],
  "configurations": [
    {"name": "baseline",    "alpha": 1.5, "beta": 1.0, "ternary_gate_penalty": 0},
    {"name": "pessimistic", "alpha": 3.0, "beta": 2.0, "ternary_gate_penalty": 0},
    {"name": "optimistic",  "alpha": 1.2, "beta": 0.5, "ternary_gate_penalty": 0}
  ],
  "microarch_params": {
    "l1i_size_kb": 16, "l1i_assoc": 4,
    "l1d_size_kb": 16, "l1d_assoc": 4,
    "l2_size_kb": 256, "l2_assoc": 8,
    "bp_type": "gshare", "bp_pht_entries": 2048,
    "pipeline_width": 1, "issue_width": 1
  },
  "benchmarks": [
    {"id": "B1", "name": "dhrystone", "warmup_insts": 1000000, "sim_insts": 100000000},
    ...
  ],
  "repetitions": 5
}
```

---

## 6. 数据处理与分析方案

### 6.1 数据采集

#### 6.1.1 模拟器输出格式

每个实验运行产生一个 JSON 结果文件：

```json
{
  "experiment_id": "B1_binary_baseline_run3",
  "benchmark": "dhrystone",
  "architecture": "RISC-V RV32IM",
  "configuration": "baseline",
  "run": 3,
  "timestamp": "2026-06-09T12:00:00Z",
  "simulated_instructions": 100000000,
  "total_cycles": 85432100,
  "counters": {
    "insts_retired": 100000000,
    "total_cycles": 85432100,
    "ipc": 1.1704,
    "branch_insts": 18200000,
    "branch_mispredicts": 455000,
    "mpki": 4.55,
    "l1i_accesses": 100000000,
    "l1i_misses": 12000,
    "l1d_accesses": 38400000,
    "l1d_misses": 560000,
    "l2_accesses": 572000,
    "l2_misses": 98000,
    "alu_operations": 45600000,
    "fp_operations": 0,
    "load_insts": 23400000,
    "store_insts": 15000000
  },
  "power_estimate": {
    "dynamic_power_mw": 125.3,
    "static_power_mw": 38.7,
    "total_energy_uj": 14008.5,
    "energy_per_inst_pj": 140.09
  }
}
```

#### 6.1.2 数据聚合脚本

```python
# scripts/aggregate_results.py
# 功能:
# 1. 扫描 results/ 目录下所有 JSON 文件
# 2. 按 (benchmark, architecture, configuration) 分组
# 3. 计算每组均值、标准差、95% 置信区间
# 4. 生成汇总 CSV: results_summary.csv
# 5. 生成 LaTeX 表格源码: results/tables/
```

### 6.2 分析框架

#### 6.2.1 主分析: 三进制 vs 二进制 性能对比

**分析 1: IPC 对比**
- 柱状图: 横轴为 14 个基准程序，纵轴为 IPC，三进制和二进制并排
- 标注统计显著性 (p < 0.05 标星号)
- 分类汇总（5 类负载各自的平均 IPC 比）

**分析 2: 执行时间加速比**
- 散点图: 横轴 = T_exec_binary, 纵轴 = T_exec_ternary
- 对角线 = 性能持平线 (x=y)
- 对角线下方 = 三进制更快

**分析 3: 微架构事件分解**
- 堆叠条形图: 每条指令平均消耗的周期分解为"有效计算"、"缓存停顿"、"分支误预测停顿"、"流水线气泡"
- 识别三进制在哪些微架构事件上有优/劣势

**分析 4: 指令效率**
- 三进制程序的动态指令数 / 二进制程序的动态指令数
- 衡量三进制 ISA 的指令表达能力

#### 6.2.2 敏感性分析

**分析 5: α 参数扫描 (三进制 ALU 门延迟因子)**
- 横轴: α ∈ {1.0, 1.2, 1.5, 2.0, 3.0, 5.0}
- 纵轴: 三进制相对性能 (T_exec_ternary / T_exec_binary)
- 交叉点 (crossover point): α_crossover = 使 EPR = 1.0 的 α 值
- **关键结论**: 如果 α_crossover > α_realistic（物理可实现的三进制门延迟），则三进制在现实中有希望

**分析 6: β 参数扫描 (三进制门能效因子)**
- 类似 α 扫描，针对每信息比特能耗

#### 6.2.3 相关性分析

**分析 7: 负载特征 vs 三进制优势**
- 对每个基准程序，提取 10+ 个程序特征（分支频率、访存密度、ILP、算术运算频率、函数调用频率、平均基本块大小、...）
- 使用多元线性回归: `Speedup_ternary = f(program_features)` 
- 识别哪些程序特征是三进制优势的预测因子
- 预期：高密度算术运算（尤其涉及取负、对称操作的）、含大量比较和符号判断的程序在三进制上优势更大

### 6.3 可视化方案

| 图表编号 | 类型 | 内容 |
|----------|------|------|
| Fig 1 | 雷达图 | 5 类负载的加速比分布 |
| Fig 2 | 热力图 | 14 基准 × 3 配置的 EPR 矩阵 |
| Fig 3 | 散点图+回归线 | 程序特征 vs Speedup |
| Fig 4 | 小提琴图 | IPC 分布（三进制 vs 二进制，按负载类别） |
| Fig 5 | 堆叠条形图 | 周期消耗分解 |
| Fig 6 | 折线图 | α-sweep 敏感性曲线 |
| Fig 7 | 折线图 | β-sweep 能效敏感性曲线 |
| Fig 8 | 表 | 汇总统计表 (±95% CI) |

### 6.4 工具链

| 工具 | 用途 |
|------|------|
| **Python 3.10+** | 数据分析主语言 |
| **pandas** | 数据加载、清洗、聚合 |
| **numpy** | 统计计算 |
| **scipy.stats** | Wilcoxon 检验、置信区间计算 |
| **matplotlib + seaborn** | 可视化 |
| **statsmodels** | 多元线性回归 |
| **Jupyter Notebook** | 交互式探索分析 |
| **LaTeX (tectonic)** | 论文写作与排版 |

---

## 7. 预期结果与核心区别分析

### 7.1 假设框架

本研究采用**竞争性假设分析 (Analysis of Competing Hypotheses, ACH)** 框架，预先定义 5 个互斥假设：

| 编号 | 假设 | 描述 |
|------|------|------|
| **H0** | 零假设 | 三进制在性能、能效、代码密度上均不优于二进制；观测到的差异为统计噪声 |
| **H1** | 信息密度优势假设 | 三进制在等价信息量操作上需要更少的指令和周期，IPC 更高，执行时间更短 |
| **H2** | 数值计算优势假设 | 三进制在数值密集型负载（信号处理、大整数）上显著优于二进制，但在控制密集和访存密集负载上无优势或劣势 |
| **H3** | 能效优势假设 | 三进制在每信息比特能耗上优于二进制（由于互连线减少、门级切换活动降低），即使在绝对性能不占优的情况下 |
| **H4** | 物理开销抵消假设 | 三进制逻辑门的物理复杂度（α > 1.5, β > 1.5）完全抵消了信息密度优势，导致在任何负载上均无净增益 |

### 7.2 预测与推理

基于理论分析和文献调研，对各假设的概率预估如下（标注置信度）：

| 假设 | 先验概率 | 推理依据 |
|------|:--------:|----------|
| H0 | 20% | 三进制的信息密度优势是信息论的严密结论，不应被完全抵消；但工程实现的不确定性存在 |
| H1 | 15% | IPC 可能更高，但周期时间因关键路径加长可能抵消 IPC 增益，导致总执行时间不确定 |
| **H2** | **35%** | **最可能**: 三进制优势是负载依赖的 (workload-dependent)。信号处理和某些数学运算中优势明显，通用计算中二进制成熟度优势更大 |
| H3 | 20% | CMOS 实现三进制门通常需要更多晶体管（每功能），但 CNTFET 等新兴器件可能逆转这一关系 |
| H4 | 10% | 即使物理开销大，"代码密度"和"指令数减少"这类非性能指标上三进制仍可能有微弱优势 |

### 7.3 预期关键发现

#### 7.3.1 定量预测

基于信息论和已知的三进制 ALU 电路复杂度，做出如下定量预测（均可被实验证伪）：

| 指标 | 预测值 | 预测区间 | 主要假设 |
|------|:------:|:--------:|----------|
| EPR (基准几何平均, α=1.5) | 0.92 | [0.75, 1.15] | 三进制 IPC 优势 (~15%) 部分被周期时间劣势 (~8%) 抵消 |
| 整数计算类 EPR | 0.85 | [0.70, 1.05] | 三进制取负 O(1)、舍入=截断对整数计算最有价值 |
| 控制密集类 EPR | 1.02 | [0.95, 1.10] | 控制流与进制无关，pack/unpack 带来轻微劣势 |
| 信号处理类 EPR | 0.78 | [0.60, 0.95] | FFT/DCT 中三进制移位 (×3^k) 和舍入性质有最大增益 |
| 动态指令数比 (T/B) | 0.85 | [0.75, 0.95] | 18-trit 指令携带更多信息量，完成任务需要更少指令 |
| 代码密度比 (B/T) | 0.88 | [0.80, 0.98] | T3-RISC 指令编码更紧凑 |
| α_crossover (使 EPR=1) | 2.3 | [1.8, 3.5] | 三进制逻辑门延迟 ≤ 2.3× 二进制门延迟时三进制有净收益 |

#### 7.3.2 定性预期

1. **三进制的"杀手级"负载是信号处理**: 平衡三进制在 FFT/DCT/滤波器中的组合优势（对称乘法表 + 截断舍入 + 取反无进位 + 基-3 步骤）可能产生超出预期的增益
2. **指令数减少是稳健的**: 即使性能不占优，三进制程序的动态指令数几乎必然少于二进制——这是信息密度差异的直接推论，不受物理实现影响
3. **三进制在密码学中是双刃剑**: 通用密码算法（AES/SHA）在三进制上无优势甚至劣势；但三进制原生密码结构（平衡对称性→密码学可逆性）可能有独特优势
4. **二进制在生态成熟度上的隐性优势**: 编译器优化、指令调度、寄存器分配等对二进制 RISC-V 已有数十年积累；三进制 T3-RISC 的编译器为手工或简陋实现，这可能使三进制性能被低估 10-30%

### 7.4 潜在风险与缓解策略

| 风险 | 概率 | 影响 | 缓解策略 |
|------|:----:|:----:|----------|
| 三进制编译器质量不足导致不公平比较 | 高 | 低估三进制性能 20-40% | ① 使用"指令计数"指标隔离编译器影响；② 手工优化关键基准程序的三进制汇编；③ 在论文中明确声明编译器成熟度差异 |
| 模拟器性能模型偏差 | 中 | 系统性能偏差 | ① 二进制模式对标 Spike；② 使用多个独立实现的交叉验证；③ α/β 扫描覆盖合理范围 |
| 基准程序选择偏差 | 中 | 结果推广性受限 | ① 5 类 14 个基准提供足够多样性；② 每类包含"二进制友好"和"三进制友好"的子测试 |
| 物理实现假设过于乐观/悲观 | 中 | 结论不可靠 | ① α/β 敏感性分析将结论从点估计变为区间估计；② 引用多篇独立文献的物理实现数据 |
| 服务器资源不足 | 低 | 实验无法完成 | ① 程序可降级运行（减少指令数）；② 选择恰当的云实例类型 |

---

## 8. 参考文献

### 8.1 三进制计算机历史与基础

[1] Hayes, B. (2001). "Third Base." *American Scientist*, 89(6), 490–494.  
    — 三进制计算的大众科学综述，信息密度推导。

[2] Brousentsov, N. P., Maslov, S. P., Ramil Alvarez, J., & Zhogolev, E. A. (2002). "Development of ternary computers at Moscow State University." *IEEE Annals of the History of Computing*, 24(1), 59–74.  
    — Setun 计算机的权威技术历史。

[3] Knuth, D. E. (1997). *The Art of Computer Programming, Volume 2: Seminumerical Algorithms* (3rd ed.). Addison-Wesley. §4.1 (Positional Number Systems).  
    — 平衡三进制数制及其性质的经典论述。

### 8.2 三进制逻辑与电路

[4] Mouftah, H. T., & Smith, K. C. (1982). "A survey of three-valued logic and its circuit implementations." *International Journal of Electronics*, 52(4), 309–332.  
    — 三值逻辑完备集、三进制门电路实现方案综述。

[5] Hurst, S. L. (1984). "Multiple-valued logic—Its status and its future." *IEEE Transactions on Computers*, C-33(12), 1160–1179.  
    — 多值逻辑（包括三值）的经典综述，含电路复杂度分析。

[6] Lin, S., Kim, Y. B., & Lombardi, F. (2011). "CNTFET-based design of ternary logic gates and arithmetic circuits." *IEEE Transactions on Nanotechnology*, 10(2), 217–225.  
    — 碳纳米管晶体管实现三进制逻辑门的最新方案，提供了物理 α 因子的参考数据。

[7] Srinivasu, B., & Sridharan, K. (2017). "A synthesis methodology for ternary logic circuits in emerging device technologies." *IEEE Transactions on Circuits and Systems I*, 64(8), 2148–2159.  
    — 三进制逻辑综合方法论，忆阻器和 CNTFET 对比。

### 8.3 计算机体系结构模拟

[8] Binkert, N., Beckmann, B., Black, G., et al. (2011). "The gem5 simulator." *ACM SIGARCH Computer Architecture News*, 39(2), 1–7.  
    — gem5 模拟器：功能模拟 + 周期精确微架构模拟的标杆。

[9] Sanchez, D., & Kozyrakis, C. (2013). "ZSim: Fast and accurate microarchitectural simulation of thousand-core systems." *Proceedings of ISCA 2013*.  
    — 快速微架构模拟方法论。

[10] Waterman, A., Lee, Y., Patterson, D. A., & Asanović, K. (2014). "The RISC-V instruction set manual, volume I: User-level ISA, version 2.0." UC Berkeley Technical Report UCB/EECS-2014-54.  
    — RISC-V 指令集规范，本研究中二进制基线 ISA。

### 8.4 基准测试与性能分析

[11] Gal-On, S., & Levy, M. (2012). "Exploring CoreMark—A benchmark maximizing simplicity and efficacy." *EEMBC Technical Report*.  
    — CoreMark 基准的设计原则和方法论。

[12] McCalpin, J. D. (1995). "Memory bandwidth and machine balance in current high performance computers." *IEEE TCCA Newsletter*.  
    — STREAM 基准的设计与分析方法。

[13] Patterson, D. A., & Hennessy, J. L. (2017). *Computer Architecture: A Quantitative Approach* (6th ed.). Morgan Kaufmann.  
    — 计算机体系结构性能分析的标准教科书。第 1 章（量化方法）、第 2 章（内存层次）、附录 B（指令集原理）。

### 8.5 功耗与能效建模

[14] Li, S., Ahn, J. H., Strong, R. D., Brockman, J. B., Tullsen, D. M., & Jouppi, N. P. (2009). "McPAT: An integrated power, area, and timing modeling framework for multicore and manycore architectures." *Proceedings of MICRO-42*.  
    — McPAT 功耗建模框架，本研究的能效模型参考。

[15] Esmaeilzadeh, H., Blem, E., St. Amant, R., Sankaralingam, K., & Burger, D. (2011). "Dark silicon and the end of multicore scaling." *Proceedings of ISCA 2011*.  
    — Dennard 缩放定律终结后的能效约束分析。

### 8.6 三进制应用与近年的复兴

[16] Li, F., Zhang, B., & Liu, B. (2016). "Ternary weight networks." *arXiv preprint arXiv:1605.04711*.  
    — 三元权重神经网络 (TWN)：深度学习推理中的三值量化。

[17] Zhu, C., Han, S., Mao, H., & Dally, W. J. (2017). "Trained ternary quantization." *Proceedings of ICLR 2017*.  
    — 训练感知的三值量化方法。

[18] Kvatinsky, S., Belousov, D., Liman, S., et al. (2014). "MAGIC—Memristor-aided logic." *IEEE Transactions on Circuits and Systems II*, 61(11), 895–899.  
    — 忆阻器辅助逻辑，天然支持多值（含三值）计算。

[19] Almurib, H. A. F., Kumar, T. N., & Lombardi, F. (2016). "Inexact designs for approximate low power addition by cell replacement." *Proceedings of DATE 2016*.  
    — 近似计算中的三进制/多值逻辑应用。

### 8.7 实验设计与统计方法

[20] Jain, R. (1991). *The Art of Computer Systems Performance Analysis*. Wiley.  
    — 计算机系统性能分析的统计方法论经典，涵盖实验设计、置信区间、假设检验。

[21] Touati, S. A. A., Worms, J., & Briais, S. (2012). "The Speedup-Test: A statistical methodology for program speedup analysis and computation." *Concurrency and Computation: Practice and Experience*, 25(10), 1419–1438.  
    — 加速比的统计显著性检验方法论。

---

## 附录 A: 项目时间线 (建议)

| 阶段 | 时间 | 里程碑 |
|------|------|--------|
| **Phase 0: 设计与规范** | 第 1-2 周 | T3-RISC ISA 完整规范、模拟器架构设计文档通过评审 |
| **Phase 1: 模拟器核心实现** | 第 3-6 周 | TritonSim 二进制模式完成，通过 Spike 对标验证 |
| **Phase 2: 三进制核心实现** | 第 7-10 周 | TritonSim 三进制模式完成，单元测试通过 |
| **Phase 3: 基准程序移植** | 第 8-10 周 (与 Phase 2 并行) | 14 个基准程序在两种 ISA 上可运行 |
| **Phase 4: 大规模模拟实验** | 第 11-12 周 | 远程服务器完成全量 420 次实验运行 |
| **Phase 5: 数据分析与论文撰写** | 第 13-16 周 | 完整分析报告 + 学术论文初稿 |
| **Phase 6: 评审与修订** | 第 17-18 周 | 内部评审 → 修改 → 投稿 |

## 附录 B: 代码仓库结构 (建议)

```
Ternary-CPU/
├── README.md
├── LICENSE
├── plan-v01.md                    # 本文件
├── docs/
│   ├── t3_risc_isa_spec.md        # T3-RISC ISA 规范
│   ├── simulator_arch.md          # 模拟器架构文档
│   └── experiment_protocol.md     # 实验协议
├── config/
│   ├── experiment_v1.json         # 主实验配置
│   └── microarch_params.json      # 微架构参数
├── src/
│   ├── core/
│   │   ├── icore_plugin.h         # 核心抽象接口
│   │   ├── binary/
│   │   │   ├── rv32im_core.h
│   │   │   ├── rv32im_core.cpp
│   │   │   ├── rv32im_decode.cpp
│   │   │   └── rv32im_execute.cpp
│   │   └── ternary/
│   │       ├── t27m_core.h
│   │       ├── t27m_core.cpp
│   │       ├── t27m_decode.cpp
│   │       ├── t27m_execute.cpp
│   │       └── trit_word.h        # TritWord<N> 模板类
│   ├── microarch/
│   │   ├── cache.h / cache.cpp
│   │   ├── branch_predictor.h / branch_predictor.cpp
│   │   ├── tlb.h / tlb.cpp
│   │   ├── pipeline.h / pipeline.cpp
│   │   └── memory_controller.h / memory_controller.cpp
│   ├── power/
│   │   ├── power_model.h
│   │   ├── activity_counter.h
│   │   └── mcpat_adapter.h
│   └── util/
│       ├── logger.h
│       ├── stats.h
│       └── config.h
├── benchmarks/
│   ├── common/                    # C 语言基准源码 (ISA 无关)
│   ├── binary/                    # RISC-V 编译产物 (.elf)
│   ├── ternary/                   # T3-RISC 汇编/编译产物
│   └── datasets/                  # 测试数据集
├── scripts/
│   ├── run_experiments.py
│   ├── aggregate_results.py
│   ├── analyze.py
│   ├── plot_results.py
│   └── deploy_aws.sh
├── tests/
│   ├── unit/
│   └── integration/
├── results/
│   ├── raw/                       # 原始 JSON 输出
│   ├── tables/                    # LaTeX 表格
│   └── figures/                   # 图表文件
└── paper/
    ├── paper.tex
    ├── references.bib
    └── figures/
```

---

## 附录 C: 术语表

| 术语 | 英文 | 定义 |
|------|------|------|
| 平衡三进制 | Balanced Ternary | 使用 {-1, 0, +1} 作为数字集的三进制数制，具有符号内嵌、取负即取反等性质 |
| trit | Ternary Digit | 三进制数字的基本单位，log₂3 ≈ 1.585 bit |
| T3-RISC | Ternary RISC | 本研究提出的平衡三进制精简指令集架构 |
| T27M | T3-RISC 27-trit Multiply variant | 27-trit 寄存器宽度的 T3-RISC 变体（含乘法），对标 RV32IM |
| α 因子 | Alpha Factor | 三进制逻辑门延迟与二进制逻辑门延迟之比 |
| β 因子 | Beta Factor | 三进制逻辑门单位切换能耗与二进制逻辑门之比 |
| EPR | Equivalent Performance Ratio | T_exec_ternary / T_exec_binary |
| 交叉点 | Crossover Point | 使 EPR = 1 的 α 值 (α_crossover) |
| IPC | Instructions Per Cycle | 每周期退役指令数 |
| MPKI | Misses Per Kilo-Instructions | 每千条指令的缓存/分支误预测次数 |
| TDD | Ternary Decision Diagram | 三值决策图，BDD 的三进制泛化 |
| ACH | Analysis of Competing Hypotheses | 竞争性假设分析，一种系统化的假设评估方法 |

---

*本文档为初稿大纲，后续将根据团队讨论和文献调研持续迭代。所有定量预测均为可证伪假设，将在正式实验中接受检验。*
