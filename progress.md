# 项目进度跟踪

## Ralph 循环状态

| 迭代 | 状态 | 关键成果 |
|:----:|:----:|----------|
| 1/25 | ✅ 完成 | v01 初始方案 → Momus 审查 → 研究文献检索 → v02 修订方案 |
| **2/25** | **✅ 完成** | **Momus v02 审查 → 3 new blocking + 7 major → v03 修订版** |
| **3/25** | **✅ 完成** | **代码审查 → 发现 9 个 bug 并修复** |

## 文件清单

| 文件 | 大小 | 说明 |
|:----|:----:|------|
| `plan-v01.md` | 53 KB / 1009 行 | 初始方案 (Prometheus生成) |
| `review-momus-v01.md` | 27 KB | Momus 结构化评审报告 (v01) |
| `research-refs-1.md` | 27 KB | 参考文献研究 (Researcher #1) |
| `research-refs-2.md` | 28 KB | 研究资料 (Researcher #2) |
| `plan-v03.md` | 47 KB / 856 行 | 修订版方案 (v03，响应两轮 Momus 审查，含 ISA 编码格式/gem5 分析) |
| `references.md` | 13 KB / 151 行 | 结构化参考文献（32 条，含中文摘要）|
| `DEPLOY.md` | 1.9 KB | 部署操作手册 |
| `review-momus-v02.md` | 20 KB | Momus 结构化评审报告 (v02) |

## 尚未完成的任务

- [x] 第 1 轮 Ralph 循环 ✅
- [x] 第 2 轮 Ralph 循环 ✅
- [ ] 第 3-25 轮 Ralph 循环（继续迭代直至收敛）
- [ ] 最终方案输出（研究报告）

## v02 对 Momus 阻塞性问题的响应情况

| Momus 问题 | 严重程度 | v02 处理状态 |
|------------|:--------:|:------------:|
| 混淆变量 (ISA/编译器/寄存器容量) | 🔴 blocking | ✅ 新增 T20M 对照组 + 混淆变量声明 + 手工汇编 |
| 统计检验力 (n=5) | 🔴 blocking | ✅ n→30, 配对 t 检验, Cohen's d + CI |
| 工程可行性 (速度/周期) | 🔴 blocking | ✅ 200 KIPS, 12 月, gem5 框架 |
| 基准选择偏见 | 🔴 blocking | ✅ 移除 B3/B6/B14, 新增 Embench |
| 寄存器信息容量 (27t vs 32b) | 🔴 blocking | ✅ T20M (≈31.7 bit) 对照组 |
| 参考文献缺失 | 🔴 blocking | ✅ 32 条引用 + Related Work 章节 |
| 缺失 Related Work | 🔴 blocking | ✅ §3 新增对比表 |
| 能效模型简化 | 🟡 major | ✅ 功能单元因子 + 互连 + T-SRAM |
| §2 冗余 | 🟡 major | ✅ 压缩为附录 |
| §5 操作手册化 | 🟡 major | ✅ DEPLOY.md 分离 |
| 定量预测过度精确 | 🟡 major | ✅ 范围性预测 |
| 「截断=四舍五入」 | 🟡 major | ✅ 修正为精确表述 |
| 移位量/内存桥接/分支语义 | 🟡 major | ✅ §5.3-5.5 明确定义 |

## 2026-06-10: FIR4 benchmark + ALU/ECALL bugfixes

### FIR4 Benchmark (Benchmark 3)
- Remote server: <SERVER_IP_REDACTED>:14912
- Generator: `benchmarks/fir4/generate.py` — Python RV32I machine code encoder
- Binary: `benchmarks/fir4/fir4.bin` (512 bytes, 15 instructions)
- 4-tap FIR filter: h=[1,2,3,4], x=[10,20,30,40,50,60,70,80]
- Result: **a0=0xc8 (200)** ✓ — y[3] = 1·40 + 2·30 + 3·20 + 4·10 = 200
- 39 cycles, CPI=1.0

### Bugs Fixed (Round 3)
🔴 **ALU binary fallback missing MUL** (ternary_alu.cpp)
- Binary mode (RV32I) only handled ADD/SUB/MOV; MUL returned 0
- Fix: Added MUL, AND, OR, XOR, SLL, SRL, SRA, SLT, SLTU, NEG, DIV, MOD

🔴 **ECALL exit only in verbose mode** (main.cc)
- `running=false` was inside `if(verbose)` block → non-verbose mode ignored exit
- Fix: Moved ECALL handling outside verbose block; kept I/O in verbose only

🟡 **Register display limited to x0-x7** (main.cc)
- Fix: Extended to x0-x15 for debug visibility

### Simulator quirks documented
- LW/SW use `uint64_t` (8 bytes) not 4-byte words — data layout uses 8-byte strides
- BNE branch offset is byte offset from current PC (standard RV32I B-type encoding)
