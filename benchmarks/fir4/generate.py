#!/usr/bin/env python3
"""Generate RV32I FIR4 benchmark binary for TritonSim.

The sim uses 8-byte (uint64_t) LW/SW, so data layout uses 8-byte words.
Coefficients [1,2,3,4] at 0x100, input [10,20,30,40,50,60,70,80] at 0x120.

Algorithm: y[3] = sum_{k=0}^{3} h[k] * x[3-k]
= 1*40 + 2*30 + 3*20 + 4*10 = 200
"""

import struct

def sign_extend_12(v):
    v = v & 0xFFF
    if v & 0x800:
        v |= 0xFFFFF000
    return v & 0xFFFFFFFF

def rtype(funct7, rs2, rs1, funct3, rd, opcode):
    return (funct7 << 25) | (rs2 << 20) | (rs1 << 15) | (funct3 << 12) | (rd << 7) | opcode

def itype(imm12, rs1, funct3, rd, opcode):
    return (imm12 << 20) | (rs1 << 15) | (funct3 << 12) | (rd << 7) | opcode

def btype(imm13, rs2, rs1, funct3, opcode):
    """imm13 is the signed byte offset (bit 0 always 0 for RV32I)."""
    imm = imm13 & 0x1FFE
    b12 = (imm >> 12) & 1
    b11 = (imm >> 11) & 1
    b10_5 = (imm >> 5) & 0x3F
    b4_1 = (imm >> 1) & 0xF
    return (b12 << 31) | (b10_5 << 25) | (rs2 << 20) | (rs1 << 15) | (funct3 << 12) | (b4_1 << 8) | (b11 << 7) | opcode

x0, t0, t1, t2, a0, a7 = 0, 5, 6, 7, 10, 17
t3, t4, t5 = 28, 29, 30

OP_IMM    = 0b0010011
OP_OP     = 0b0110011
OP_BRANCH = 0b1100011
OP_LOAD   = 0b0000011
OP_SYSTEM = 0b1110011

insts = []

# PC 0x00: li t0, 0x100 → ADDI t0, x0, 256
insts.append(itype(256, x0, 0b000, t0, OP_IMM))

# PC 0x04: li t1, 0x120 → ADDI t1, x0, 0x120
insts.append(itype(0x120, x0, 0b000, t1, OP_IMM))

# PC 0x08: addi t1, t1, 24 → t1 = &x[3] (offset 3*8 bytes)
insts.append(itype(24, t1, 0b000, t1, OP_IMM))

# PC 0x0C: li a0, 0 → ADDI a0, x0, 0
insts.append(itype(0, x0, 0b000, a0, OP_IMM))

# PC 0x10: li t2, 4 → ADDI t2, x0, 4
insts.append(itype(4, x0, 0b000, t2, OP_IMM))

# --- loop start: insts[5] at PC = 5*4 = 0x14 ---
loop_idx = len(insts)  # = 5
loop_pc = loop_idx * 4  # = 0x14

# PC 0x14: lw t3, 0(t0)
insts.append(itype(0, t0, 0b010, t3, OP_LOAD))

# PC 0x18: lw t4, 0(t1)
insts.append(itype(0, t1, 0b010, t4, OP_LOAD))

# PC 0x1C: mul t5, t3, t4
insts.append(rtype(0b0000001, t4, t3, 0b000, t5, OP_OP))

# PC 0x20: add a0, a0, t5
insts.append(rtype(0b0000000, t5, a0, 0b000, a0, OP_OP))

# PC 0x24: addi t0, t0, 8
insts.append(itype(8, t0, 0b000, t0, OP_IMM))

# PC 0x28: addi t1, t1, -8
insts.append(itype(sign_extend_12(-8), t1, 0b000, t1, OP_IMM))

# PC 0x2C: addi t2, t2, -1
insts.append(itype(sign_extend_12(-1), t2, 0b000, t2, OP_IMM))

# PC 0x30: bnez t2, loop → BNE t2, x0, offset
bne_idx = len(insts)  # = 12
bne_pc = bne_idx * 4  # = 0x30
branch_offset = loop_pc - bne_pc  # 0x14 - 0x30 = -0x1C = -28
print(f"Branch: insts[{bne_idx}] PC=0x{bne_pc:x} -> insts[{loop_idx}] PC=0x{loop_pc:x}, byte_offset={branch_offset}")
insts.append(btype(branch_offset, x0, t2, 0b001, OP_BRANCH))

# PC 0x34: li a7, 93 → ADDI a7, x0, 93
insts.append(itype(93, x0, 0b000, a7, OP_IMM))

# PC 0x38: ecall
insts.append(itype(0, x0, 0b000, x0, OP_SYSTEM))

# Build binary
binary_size = 0x200
binary = bytearray(binary_size)

for i, insn in enumerate(insts):
    struct.pack_into("<I", binary, i * 4, insn & 0xFFFFFFFF)

coeffs = [1, 2, 3, 4]
for i, c in enumerate(coeffs):
    struct.pack_into("<Q", binary, 0x100 + i * 8, c)

inputs = [10, 20, 30, 40, 50, 60, 70, 80]
for i, v in enumerate(inputs):
    struct.pack_into("<Q", binary, 0x120 + i * 8, v)

output_path = "/tmp/fir4.bin"
with open(output_path, "wb") as f:
    f.write(binary)

print(f"\nGenerated {output_path} ({len(binary)} bytes, {len(insts)} instructions)")
print("Disassembly:")
for i, insn in enumerate(insts):
    print(f"  PC 0x{i*4:04x}: 0x{insn:08x}")
print(f"\nData:")
print(f"  Coeffs @0x100: {coeffs}")
print(f"  Input  @0x120: {inputs}")
print(f"  Expected a0 = 1*40 + 2*30 + 3*20 + 4*10 = 200 (0xc8)")
