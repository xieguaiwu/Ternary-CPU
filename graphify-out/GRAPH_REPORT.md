# Graph Report - Ternary-CPU  (2026-07-29)

## Corpus Check
- 49 files · ~48,388 words
- Verdict: corpus is large enough that graph structure adds value.

## Summary
- 795 nodes · 1139 edges · 63 communities (61 shown, 2 thin omitted)
- Extraction: 96% EXTRACTED · 4% INFERRED · 0% AMBIGUOUS · INFERRED: 44 edges (avg confidence: 0.79)
- Token cost: 0 input · 0 output

## Community Hubs (Navigation)
- Config
- TritWord
- TernaryALU
- 审稿报告：plan-v01.md — 三进制 vs 二进制 CPU 大规模模拟对比实验
- PowerModel
- TernaryBridge
- RV32IDecoder
- build_crc32.py
- DecodedInsn
- 第一部分：v01 Blocking 问题验证
- encode_mat4.py
- build_aes128.py
- build_mat4_full.py
- build_nbody.py
- Findings by Topic
- T27MDecoder
- build_qsort.py
- build_st.py
- build_sha256.py
- ❌ 缺失的（按 Oracle 优先级）
- 4.2 基准测试列表
- 2.2 平衡三进制理论基础
- T20MDecoder
- 5. 远程服务器部署方案
- 三进制 vs 二进制 CPU 大规模模拟对比实验 — 行动方案 v03
- 6.3 统计方法（v03 修正版）
- 部署指南
- 3. 模拟器架构设计
- 6. 数据处理与分析方案
- 项目进度跟踪
- TritonSim v0.3 — Ternary vs Binary CPU Simulation Framework
- analyze_experiment
- 🏛️ Architecture PC Review — Ternary vs Binary CPU Comparison
- run_single
- DecoderBase
- TritonSim 项目上下文记忆 — 2026-06-10
- Cross-reference: all paper claims vs experimental data at /root/TritonSim/results/all_results.json
- 8. 参考文献
- 4. 模拟器架构设计
- 5. ISA 设计
- TritonSim 对比实验最终报告
- 3.3 模块详细设计
- 7. 预期结果与核心区别分析
- 13. 参考文献
- 7. 能效模型
- t20m_decoder.cpp
- generate.py
- 核心结果
- 三进制 vs 二进制 CPU 大规模模拟对比实验：行动方案大纲
- 🔴 CRITICAL — Missing Without Which the Paper Is Rejected
- 🟡 STRONGLY RECOMMENDED — Substantially Improves Paper Quality
- 1. 研究背景与动机
- 1. 研究背景与动机
- 9. 数据处理与分析方案
- 双重审查结论
- 已修复的 18+ Bug
- 10. 预期结果与分析框架
- 2. 理论基础
- 12. 未来工作
- 3. 相关工作
- 附录 B: 二进制基础（简要）
- submit_all.sh

## God Nodes (most connected - your core abstractions)
1. `TernaryALU` - 37 edges
2. `TritWord` - 37 edges
3. `execute` - 29 edges
4. `DecodedInsn` - 24 edges
5. `RV32IDecoder` - 22 edges
6. `三进制 vs 二进制 CPU 大规模模拟对比实验 — 行动方案 v03` - 18 edges
7. `Config` - 17 edges
8. `T20MDecoder` - 15 edges
9. `T27MDecoder` - 15 edges
10. `build()` - 13 edges

## Surprising Connections (you probably didn't know these)
- `main()` --calls--> `execute`  [INFERRED]
  tests/test_trit_word.cpp → src/alu/ternary_alu.h
- `main()` --calls--> `decode`  [INFERRED]
  tests/test_trit_word.cpp → src/isa/rv32i_decoder.h
- `main()` --calls--> `execute`  [INFERRED]
  tests/test_ternary_alu.cpp → src/alu/ternary_alu.h
- `main()` --calls--> `init_tables`  [EXTRACTED]
  tests/test_trit_word.cpp → src/alu/ternary_alu.h
- `main()` --calls--> `decode`  [INFERRED]
  tests/test_decoders.cpp → src/isa/t20m_decoder.h

## Import Cycles
- None detected.

## Communities (63 total, 2 thin omitted)

### Community 0 - "Config"
Cohesion: 0.07
Nodes (42): AluOp, alu_op_name(), AluBase, create, estimated_gate_count, execute, name, AluInput (+34 more)

### Community 1 - "TritWord"
Cohesion: 0.07
Nodes (39): N, pair, array, string, TritWord, abs, add_trits, compare (+31 more)

### Community 2 - "TernaryALU"
Cohesion: 0.15
Nodes (36): Add5Result, TernaryALU, abs_ternary, add5_lut_, add_5trits, add_ternary, and_ternary, compare_ternary (+28 more)

### Community 3 - "审稿报告：plan-v01.md — 三进制 vs 二进制 CPU 大规模模拟对比实验"
Cohesion: 0.06
Nodes (35): 1.1 「唯一变量原则」被系统性违反, 1.2 统计检验力严重不足, 1.3 预热策略定义模糊, 1. 方法论严谨性, 2.1 模拟速度估算严重偏乐观, 2.2 模拟器开发工作量被严重低估, 2.3 基准程序编译链可行性存疑, 2. 可行性评估 (+27 more)

### Community 4 - "PowerModel"
Cohesion: 0.10
Nodes (16): ArchParams, GateParams, PowerModel, Compute dynamic power for a functional unit, Gate-level parameters for a functional unit, Compute interconnect power based on data width and switching, Simplified leakage power estimation, Energy Perf Ratio: binary_total / ternary_total (>1 means ternary more… (+8 more)

### Community 5 - "TernaryBridge"
Cohesion: 0.11
Nodes (20): array, IsaType, insn_bytes_for(), isa_name(), main(), print_help(), array, pack_word() (+12 more)

### Community 6 - "RV32IDecoder"
Cohesion: 0.10
Nodes (16): IsaType, RV32IDecoder, decode, OP_AMO, OP_AUIPC, OP_BRANCH, OP_JAL, OP_JALR (+8 more)

### Community 7 - "build_crc32.py"
Cohesion: 0.19
Nodes (21): add(), addi(), andi(), bne(), bt(), build(), crc32_compute(), crc32_table() (+13 more)

### Community 8 - "DecodedInsn"
Cohesion: 0.12
Nodes (16): InsnFormat, DecodedInsn, format, funct3, funct7, immediate, insn_bytes, is_valid (+8 more)

### Community 9 - "第一部分：v01 Blocking 问题验证"
Cohesion: 0.10
Nodes (19): 1. 混淆变量处理 — 🟡 **部分解决**, 2. 统计检验力 — 🟡 **部分解决**, 3. 工程可行性 — 🟡 **部分解决，存在数学错误**, 4. 基准选择 — ✅ **已解决**, 5. 寄存器信息容量 — 🟡 **部分解决（见问题 1a）**, 6. 参考文献 — ✅ **已解决**, 7. Related Work 章节 — ✅ **已解决**, 审稿报告：plan-v02.md — 三进制 vs 二进制 CPU 对比实验 v02 (+11 more)

### Community 10 - "encode_mat4.py"
Cohesion: 0.22
Nodes (17): add(), addi(), bne(), btype(), build_matrices(), build_program(), ecall(), itype() (+9 more)

### Community 11 - "build_aes128.py"
Cohesion: 0.25
Nodes (16): add(), addi(), bne(), bt(), build(), ecall(), it(), li() (+8 more)

### Community 12 - "build_mat4_full.py"
Cohesion: 0.26
Nodes (16): add(), addi(), bne(), btype(), build(), ecall(), itype(), li() (+8 more)

### Community 13 - "build_nbody.py"
Cohesion: 0.23
Nodes (16): add(), addi(), beq(), bne(), bt(), build(), ecall(), it() (+8 more)

### Community 14 - "Findings by Topic"
Cohesion: 0.12
Nodes (16): Dropped Sources, Findings by Topic, Gaps, Kept Sources (Directly Referenced), Research: Ternary vs Binary CPU Comparison — Supporting Literature, Sources, Suggested Next Steps for Experiment Design, Summary (+8 more)

### Community 15 - "T27MDecoder"
Cohesion: 0.14
Nodes (13): extract_trit_27(), IsaType, T27MDecoder, decode, get_trits, IMM_TRITS, OFFSET_TRITS, OPCODE_TRITS (+5 more)

### Community 16 - "build_qsort.py"
Cohesion: 0.28
Nodes (15): add(), addi(), bne(), bt(), build(), ecall(), it(), li() (+7 more)

### Community 17 - "build_st.py"
Cohesion: 0.28
Nodes (15): add(), addi(), bne(), bt(), build(), ecall(), it(), li() (+7 more)

### Community 18 - "build_sha256.py"
Cohesion: 0.29
Nodes (14): add(), addi(), bne(), bt(), build(), ecall(), it(), li() (+6 more)

### Community 19 - "❌ 缺失的（按 Oracle 优先级）"
Cohesion: 0.14
Nodes (13): 🔴 C1: T20M/T27M 基准数据 (4-6 周), 🔴 C2: 统计分析, 🔴 C3: 能耗模型校准, 🔴 C5: 缓存/内存子系统 (3-4 周), 🟡 R1: 标准基准 (Embench-IoT), TritonSim 论文就绪状态, 分析框架, 基准与验证 (+5 more)

### Community 20 - "4.2 基准测试列表"
Cohesion: 0.15
Nodes (13): 4.1 设计原则, 4.2.1 类别 A: 整数计算密集型 (Integer Compute), 4.2.2 类别 B: 控制密集型 (Control-Intensive), 4.2.3 类别 C: 内存密集型 (Memory-Intensive), 4.2.4 类别 D: 信号处理 (Signal Processing), 4.2.5 类别 E: 安全与密码学 (Security/Crypto), 4.2 基准测试列表, 4.3.1 一级指标 (直接测量) (+5 more)

### Community 21 - "2.2 平衡三进制理论基础"
Cohesion: 0.17
Nodes (12): 2.1.1 布尔代数与二进制逻辑, 2.1.2 二进制 RISC 微架构基础, 2.1 二进制计算基础, 2.2.1 平衡三进制数制, 2.2.2 三进制逻辑代数, 2.2.3 三进制与二进制的理论比较, 2.2 平衡三进制理论基础, 2.3.1 数据通路差异 (+4 more)

### Community 22 - "T20MDecoder"
Cohesion: 0.17
Nodes (9): IsaType, T20MDecoder, IMM_TRITS, OFFSET_TRITS, OPCODE_TRITS, RD_TRITS, RS1_TRITS, RS2_TRITS (+1 more)

### Community 23 - "5. 远程服务器部署方案"
Cohesion: 0.18
Nodes (11): 5.1.1 模拟规模, 5.1.2 模拟器性能估算, 5.1.3 推荐服务器配置, 5.1 计算需求估算, 5.2 部署方案对比, 5.3 自动化实验流水线, 5.4 实验配置管理, 5. 远程服务器部署方案 (+3 more)

### Community 24 - "三进制 vs 二进制 CPU 大规模模拟对比实验 — 行动方案 v03"
Cohesion: 0.18
Nodes (11): 11.1 阶段划分（修正版）, 11.2 风险缓解, 11. 项目时间线与里程碑, 8.1 计算资源需求, 8.2 并行策略, 8.3 云平台选择, 8. 远程服务器部署方案, 三进制 vs 二进制 CPU 大规模模拟对比实验 — 行动方案 v03 (+3 more)

### Community 25 - "6.3 统计方法（v03 修正版）"
Cohesion: 0.18
Nodes (11): 6.1 设计原则（更新）, 6.2 基准列表（修正版，8 个基准 × 2 组）, 6.3.1 预注册主端点 (Primary Endpoints), 6.3.2 重复次数与方差控制, 6.3.3 统计检验, 6.3.4 伪重复控制, 6.3 统计方法（v03 修正版）, 6.4 评价指标 (+3 more)

### Community 26 - "部署指南"
Cohesion: 0.20
Nodes (8): 1. 环境要求, 2.1 Docker 方式, 2.2 裸机方式, 2. 快速部署, 3. AWS 部署, 4. 实验调度, 5. 输出与日志, 部署指南

### Community 27 - "3. 模拟器架构设计"
Cohesion: 0.20
Nodes (10): 3.1.1 设计哲学, 3.1.2 技术选型, 3.1.3 不使用 Rust/Python 的理由, 3.1 总体设计原则, 3.2 模拟器整体架构, 3.4.1 单元测试, 3.4.2 集成测试, 3.4.3 性能模型校准 (+2 more)

### Community 28 - "6. 数据处理与分析方案"
Cohesion: 0.20
Nodes (10): 6.1.1 模拟器输出格式, 6.1.2 数据聚合脚本, 6.1 数据采集, 6.2.1 主分析: 三进制 vs 二进制 性能对比, 6.2.2 敏感性分析, 6.2.3 相关性分析, 6.2 分析框架, 6.3 可视化方案 (+2 more)

### Community 29 - "项目进度跟踪"
Cohesion: 0.20
Nodes (9): 2026-06-10: FIR4 benchmark + ALU/ECALL bugfixes, Bugs Fixed (Round 3), FIR4 Benchmark (Benchmark 3), Ralph 循环状态, Simulator quirks documented, v02 对 Momus 阻塞性问题的响应情况, 尚未完成的任务, 文件清单 (+1 more)

### Community 30 - "TritonSim v0.3 — Ternary vs Binary CPU Simulation Framework"
Cohesion: 0.20
Nodes (9): Architecture, Build, ISAs, License, Power Model, Project Status, Publications & References, Run Experiments (+1 more)

### Community 31 - "analyze_experiment"
Cohesion: 0.29
Nodes (9): analyze_experiment(), compute_descriptive(), load_results(), main(), paired_ttest(), Full analysis of experiment results, Load all experiment results from directory, Compute descriptive statistics (+1 more)

### Community 32 - "🏛️ Architecture PC Review — Ternary vs Binary CPU Comparison"
Cohesion: 0.22
Nodes (9): 🏛️ Architecture PC Review — Ternary vs Binary CPU Comparison, Executive Summary, Final Verdict, N1. RTL/FPGA Verification of Ternary ALU, N2. Multi-Program Workload / OS Overhead Analysis, N3. Ternary Compiler Exploration, N4. Area Estimation, 🟢 NICE-TO-HAVE — Strengthens Paper, Can Defer to Future Work (+1 more)

### Community 33 - "run_single"
Cohesion: 0.33
Nodes (8): ExperimentConfig, ExperimentResult, Run the full experiment battery, Single experiment configuration, Single experiment result, Run a single simulation experiment, run_experiment_battery(), run_single()

### Community 34 - "DecoderBase"
Cohesion: 0.22
Nodes (7): DecoderBase, decode, isa_type, name, IsaType, unique_ptr, create_decoder()

### Community 35 - "TritonSim 项目上下文记忆 — 2026-06-10"
Cohesion: 0.25
Nodes (8): TritonSim 项目上下文记忆 — 2026-06-10, 关键结论, 已完成的数据, 核心发现, 记忆索引, 远程服务器, 项目文件结构, 项目概况

### Community 36 - "Cross-reference: all paper claims vs experimental data at /root/TritonSim/results/all_results.json"
Cohesion: 0.25
Nodes (7): Cross-reference: all paper claims vs experimental data at /root/TritonSim/results/all_results.json, Data verified (all correct), Issues found and fixed, Paper Fact-Check Audit — 2026-06-11, Round 2 Review (2026-06-11 13:50), Verification date, Zero-hallucination status

### Community 37 - "8. 参考文献"
Cohesion: 0.25
Nodes (8): 8.1 三进制计算机历史与基础, 8.2 三进制逻辑与电路, 8.3 计算机体系结构模拟, 8.4 基准测试与性能分析, 8.5 功耗与能效建模, 8.6 三进制应用与近年的复兴, 8.7 实验设计与统计方法, 8. 参考文献

### Community 38 - "4. 模拟器架构设计"
Cohesion: 0.25
Nodes (8): 4.1 设计原则, 4.2 模拟栈, 4.3 微架构参数, 4.4 模拟性能估算（修正版）, 4.5.1 需要修改的 gem5 子系统, 4.5.2 关键实现决策, 4.5 gem5 扩展方案, 4. 模拟器架构设计

### Community 39 - "5. ISA 设计"
Cohesion: 0.25
Nodes (8): 5.1 设计决策, 5.2.1 T20M 指令编码格式（15-trit）, 5.2.2 T27M 指令编码格式（18-trit）, 5.2 指令集分类, 5.3 移位量编码, 5.4 内存桥接, 5.5 分支比较语义, 5. ISA 设计

### Community 40 - "TritonSim 对比实验最终报告"
Cohesion: 0.29
Nodes (4): TritonSim 对比实验最终报告, 实验设置, 文件清单, 方法论要点

### Community 41 - "3.3 模块详细设计"
Cohesion: 0.29
Nodes (7): 3.3.1 核心抽象层 (`src/core/`), 3.3.2 二进制核心插件 (`src/core/binary/`), 3.3.3 三进制核心插件 (`src/core/ternary/`), 3.3.4 共享微架构组件 (`src/microarch/`), 3.3.5 流水线模型, 3.3.6 三进制-二进制内存接口, 3.3 模块详细设计

### Community 42 - "7. 预期结果与核心区别分析"
Cohesion: 0.29
Nodes (7): 7.1 假设框架, 7.2 预测与推理, 7.3.1 定量预测, 7.3.2 定性预期, 7.3 预期关键发现, 7.4 潜在风险与缓解策略, 7. 预期结果与核心区别分析

### Community 43 - "13. 参考文献"
Cohesion: 0.29
Nodes (7): 13. 参考文献, 三进制 CPU, 历史与先驱, 开放源码模拟器, 方法与基准, 电路与器件, 能效与理论

### Community 44 - "7. 能效模型"
Cohesion: 0.29
Nodes (7): 7.1 模型架构, 7.2 功能单元因子（更新版）, 7.3.1 短路功耗与漏电流, 7.3 互连功耗, 7.4 时钟树与存储, 7.5 敏感性分析, 7. 能效模型

### Community 45 - "t20m_decoder.cpp"
Cohesion: 0.33
Nodes (5): extract_trit(), decode, get_trits, sign_extend_trit, main()

### Community 47 - "核心结果"
Cohesion: 0.33
Nodes (6): 1. 代码密度, 2. 指令计数 (相同算法), 3. 性能 (CPI), 4. 能耗 (双线编码保守假设), 5. 敏感性分析, 核心结果

### Community 48 - "三进制 vs 二进制 CPU 大规模模拟对比实验：行动方案大纲"
Cohesion: 0.33
Nodes (5): 三进制 vs 二进制 CPU 大规模模拟对比实验：行动方案大纲, 目录, 附录 A: 项目时间线 (建议), 附录 B: 代码仓库结构 (建议), 附录 C: 术语表

### Community 49 - "🔴 CRITICAL — Missing Without Which the Paper Is Rejected"
Cohesion: 0.33
Nodes (6): C1. No T20M/T27M Benchmark Simulation Results Exist, C2. No Statistical Analysis with Measured Data, C3. Power Model Not Calibrated / Not Run on Measured Statistics, C4. ISA Capability Gap Analysis Missing, C5. No Cache/Memory Subsystem Simulation, 🔴 CRITICAL — Missing Without Which the Paper Is Rejected

### Community 50 - "🟡 STRONGLY RECOMMENDED — Substantially Improves Paper Quality"
Cohesion: 0.33
Nodes (6): R1. No Standard Benchmark Suite Representation, R2. No Dynamic Instruction Mix Analysis, R3. No Quantitative Comparison to Prior Work, R4. Single-Line vs Dual-Line Encoding Analysis Not Grounded, R5. No Simulation Validation Against Real Hardware, 🟡 STRONGLY RECOMMENDED — Substantially Improves Paper Quality

### Community 51 - "1. 研究背景与动机"
Cohesion: 0.40
Nodes (5): 1.1 问题的提出, 1.2 现有研究的局限性, 1.3 本研究的贡献, 1.4 范围与假设, 1. 研究背景与动机

### Community 52 - "1. 研究背景与动机"
Cohesion: 0.40
Nodes (5): 1.1 问题的提出, 1.2 现有研究的局限性（更新）, 1.3 本研究的贡献, 1.4 范围与假设, 1. 研究背景与动机

### Community 53 - "9. 数据处理与分析方案"
Cohesion: 0.40
Nodes (5): 9.0 可重复性声明, 9.1 数据流水线, 9.2 分析步骤, 9.3 分析框架, 9. 数据处理与分析方案

### Community 55 - "双重审查结论"
Cohesion: 0.50
Nodes (4): Momus 审查, Oracle 审查, 两审一致结论, 双重审查结论

### Community 56 - "已修复的 18+ Bug"
Cohesion: 0.50
Nodes (4): Round 1: 9 bugs, Round 2: 4 bugs, 已修复的 18+ Bug, 编译/构建期修复: 10+ issues

### Community 57 - "10. 预期结果与分析框架"
Cohesion: 0.50
Nodes (4): 10.1 关键假设 (ACH), 10.2 定量预测（范围性）, 10.3 可证伪性声明, 10. 预期结果与分析框架

### Community 58 - "2. 理论基础"
Cohesion: 0.50
Nodes (4): 2.1 二进制计算关键约束, 2.2 平衡三进制基础, 2.3 底数经济理论, 2. 理论基础

### Community 59 - "12. 未来工作"
Cohesion: 0.67
Nodes (3): 12.1 短期扩展, 12.2 长期方向, 12. 未来工作

### Community 60 - "3. 相关工作"
Cohesion: 0.67
Nodes (3): 3.1 对比表格, 3.2 核心差距分析, 3. 相关工作

### Community 61 - "附录 B: 二进制基础（简要）"
Cohesion: 0.67
Nodes (3): B.1 布尔代数与二进制逻辑, B.2 二进制 RISC 微架构, 附录 B: 二进制基础（简要）

## Knowledge Gaps
- **339 isolated node(s):** `submit_all.sh script`, `rs1_val`, `rs2_val`, `immediate`, `op` (+334 more)
  These have ≤1 connection - possible missing edges or undocumented components.
- **2 thin communities (<3 nodes) omitted from report** — run `graphify query` to explore isolated nodes.

## Suggested Questions
_Questions this graph is uniquely positioned to answer:_

- **Why does `三进制 vs 二进制 CPU 大规模模拟对比实验 — 行动方案 v03` connect `三进制 vs 二进制 CPU 大规模模拟对比实验 — 行动方案 v03` to `2. 理论基础`, `4. 模拟器架构设计`, `5. ISA 设计`, `13. 参考文献`, `7. 能效模型`, `1. 研究背景与动机`, `9. 数据处理与分析方案`, `10. 预期结果与分析框架`, `部署指南`, `12. 未来工作`, `3. 相关工作`, `附录 B: 二进制基础（简要）`, `6.3 统计方法（v03 修正版）`?**
  _High betweenness centrality (0.027) - this node is a cross-community bridge._
- **Why does `DecodedInsn` connect `DecodedInsn` to `Config`, `RV32IDecoder`, `t20m_decoder.cpp`, `T27MDecoder`, `insn.h`?**
  _High betweenness centrality (0.022) - this node is a cross-community bridge._
- **Are the 25 inferred relationships involving `execute` (e.g. with `abs_ternary` and `add_ternary`) actually correct?**
  _`execute` has 25 INFERRED edges - model-reasoned connections that need verification._
- **What connects `submit_all.sh script`, `rs1_val`, `rs2_val` to the rest of the system?**
  _339 weakly-connected nodes found - possible documentation gaps or missing edges._
- **Should `Config` be split into smaller, more focused modules?**
  _Cohesion score 0.06717687074829932 - nodes in this community are weakly interconnected._
- **Should `TritWord` be split into smaller, more focused modules?**
  _Cohesion score 0.070578231292517 - nodes in this community are weakly interconnected._
- **Should `审稿报告：plan-v01.md — 三进制 vs 二进制 CPU 大规模模拟对比实验` be split into smaller, more focused modules?**
  _Cohesion score 0.05555555555555555 - nodes in this community are weakly interconnected._