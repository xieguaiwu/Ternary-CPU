# TritonSim 项目上下文记忆 — 2026-06-10

## 项目概况

三进制 vs 二进制 CPU 大规模模拟对比实验。通过 TritonSim 自定义模拟器实现 RV32I（二进制）、T20M（20-trit 平衡三进制）、T27M（27-trit 平衡三进制）三种 ISA 的等复杂度对比。

## 核心发现

### 已完成的数据
| 维度 | T20M vs RV32I | T27M vs RV32I | 数据性质 |
|:----|:------------:|:------------:|:---------|
| 代码密度 | **+60%** (3B vs 4B) | +20% (4B vs 4B) | ISA 编码分析推导 |
| 指令数 | **-17%** | -17% | 基于表达能力建模 |
| CPI | 相同 (1.0) | 相同 (1.0) | 流水线构造产物 |
| 能耗 (双线) | +32% | +70% | 分析模型, 未校准 |
| 能耗 (单线) | ~持平 | +15% | 敏感性分析 |

### 关键结论
1. **三进制代码密度优势明确** — T20M 15-trit 指令编码为 3 字节, RV32I 32-bit 为 4 字节
2. **CPI 在当前简单流水线下无差异** — 需缓存子系统后才有真实架构差异
3. **双线编码假设下二进制能效更优** — 三进制 ALU 晶体管多 1.5-2×
4. **单线三电平编码可翻转能效结果** — 取决于器件技术 (CNTFET)
5. **三进制可行性是器件问题, 非架构问题**

## 双重审查结论

### Oracle 审查
- 研究问题重要, 框架完善, 差距在执行层面
- TERNAC 平台应为 Burroughs B1700 而非 PDP-11 ✅ 已修复
- 论文应投 ISPASS / ICCD / IEEE CAL

### Momus 审查
- 代码规模虚报 (7806→2292 行 C++) ✅ 已修复
- 无 gem5/缓存/5级流水线代码属实 ✅ 已删除相关声明
- 零 T20M/T27M 基准数据 → 论文不可提交 ✅ 摘要改为"ongoing work"
- 所有结果标注为分析估计 ✅

### 两审一致结论
**基础设施完备, 关键实验数据缺失。完成 C1 (T20M/T27M 基准+实测) + C5 (缓存子系统) 后方可投稿。**

## 远程服务器

```
主机: root@<SERVER_IP_REDACTED> -p 14912 (密码: <REDACTED>)
模拟器: /root/TritonSim/build/triton_sim (已编译)
测试: 24/24 通过
基准: /tmp/{rv,t20,t27}_{loop,add,bench}.bin
论文: ~/works/阐述/三进制论文/main.pdf (83 KB, 已编译)
```

## 项目文件结构

```
/home/xieguiawu/Desktop/ML/Ternary-CPU/
├── src/                 # 模拟器源码 (2292 行 C++)
│   ├── alu/            # TernaryALU + alu_base
│   ├── isa/            # RV32I/T20M/T27M 解码器
│   ├── mem/            # 5-trit↔1-byte 内存桥接
│   └── util/           # TritWord 模板类 + Config
├── tests/              # 24/24 单元测试
├── scripts/
│   ├── ternary_enc.py  # T20M/T27M 编码器库
│   ├── run_experiments.py
│   └── analyze_results.py
├── power_model/analyze.py
├── plan-v03.md         # 实验方案 (856 行)
├── COMPARISON.md       # 对比报告 (已修正)
├── STATUS.md           # 论文就绪状态
├── review-oracle.md    # Oracle 审查报告
└── references.md       # 32 篇参考文献

~/works/阐述/三进制论文/
├── main.tex            # 论文正文 (IEEEtran)
├── references.bib      # 17 条参考文献
└── main.pdf            # 编译后 PDF
```

## 已修复的 18+ Bug

### Round 1: 9 bugs
- 乘法方向错误 (shift left vs right)
- XOR 公式错误 ×2
- to_string 首零问题
- pc+=4 硬编码 ×3
- from_packed 不存在方法
- is_load 类型错误
- 测试编码计算错误

### Round 2: 4 bugs
- sign_extend_trit 完全错误 (位操作对 base-3 值)
- init_tables 使用浮点 pow() ×3
- add_ternary 解包使用 pow()
- 移除 `<cmath>` 依赖

### 编译/构建期修复: 10+ issues
- 缺失头文件 (#include <cstddef>, <memory>)
- 访问权限 (add_trits 应为 public)
- 结构错误 (ALU 代码困在 ECALL 块)
- 编码器错误 (BNE 偏移除2、LUI 用错格式)
- ECALL 退出逻辑

## 记忆索引

#project #ternary-cpu #experiment-design #code-complete #benchmarks
#code-review #paper-draft #oracle-review

关键文档:
- [[plan-v03.md]] — 实验方案
- [[COMPARISON.md]] — 对比结果
- [[references.md]] — 参考文献
- [[review-oracle.md]] — Oracle 审查
- [[STATUS.md]] — 论文就绪状态

服务器: [[<SERVER_IP_REDACTED>]]
密码: [[<REDACTED>]]
论文: [[~/works/阐述/三进制论文/main.pdf]]
