#!/usr/bin/env python3
"""
Encode RV32I assembly for mat4 (4×4 matrix multiplication single-element) to machine code.
Writes the binary to /tmp/mat4.bin with program at 0x0 and data at 0x100, 0x140.

Computes C[0][0] = sum_{k=0}^{3} A[0][k] * B[k][0].
Expected: A[i][j]=i+j, B[i][j]=i-j, result = 14.

Usage: python3 encode_mat4.py [/tmp/mat4.bin]
"""

import struct
import sys

# RV32I register numbers (ABI names)
x0 = ra = sp = gp = tp = 0
x0, ra, sp, gp, tp = 0, 1, 2, 3, 4
t0, t1, t2 = 5, 6, 7
s0, s1 = 8, 9
a0, a1, a2, a3, a4, a5, a6, a7 = 10, 11, 12, 13, 14, 15, 16, 17
t3, t4, t5, t6 = 28, 29, 30, 31
zero = 0

OP_IMM, OP = 0x13, 0x33
LUI, BRANCH, LOAD, STORE, SYSTEM = 0x37, 0x63, 0x03, 0x23, 0x73

F3_ADD, F3_SLL, F3_SLT, F3_XOR, F3_SRL = 0, 1, 2, 4, 5

F7_NORM, F7_MUL = 0x00, 0x01


def itype(imm12, rs1, funct3, rd, opcode):
    return ((imm12 & 0xFFF) << 20) | ((rs1 & 0x1F) << 15) | ((funct3 & 0x7) << 12) | ((rd & 0x1F) << 7) | opcode

def rtype(funct7, rs2, rs1, funct3, rd, opcode):
    return ((funct7 & 0x7F) << 25) | ((rs2 & 0x1F) << 20) | ((rs1 & 0x1F) << 15) | ((funct3 & 0x7) << 12) | ((rd & 0x1F) << 7) | opcode

def btype(offset, rs2, rs1, funct3, opcode):
    """offset: 13-bit signed byte offset, bit 0 implicit 0"""
    imm = offset & 0x1FFF
    if imm & 0x1000: imm |= ~0x1FFF  # sign-extend within 13 bits
    return ((imm >> 12) & 1) << 31 | ((imm >> 5) & 0x3F) << 25 | ((rs2 & 0x1F) << 20) | ((rs1 & 0x1F) << 15) | ((funct3 & 0x7) << 12) | ((imm >> 1) & 0xF) << 8 | ((imm >> 11) & 1) << 7 | opcode

def utype(imm20, rd, opcode):
    return ((imm20 & 0xFFFFF) << 12) | ((rd & 0x1F) << 7) | opcode

# helpers
def addi(rd, rs1, imm): return itype(imm & 0xFFF, rs1, F3_ADD, rd, OP_IMM)
def add(rd, rs1, rs2):  return rtype(F7_NORM, rs2, rs1, F3_ADD, rd, OP)
def mul(rd, rs1, rs2):  return rtype(F7_MUL, rs2, rs1, F3_ADD, rd, OP)
def lw(rd, rs1, off):   return itype(off & 0xFFF, rs1, F3_SLT, rd, LOAD)
def bne(rs1, rs2, off): return btype(off, rs2, rs1, F3_SLL, BRANCH)
def ecall():            return itype(0, 0, 0, 0, SYSTEM)


def li(rd, imm):
    """Pseudo: load immediate. Returns list of instructions."""
    if -2048 <= imm < 2048:
        return [addi(rd, zero, imm)]
    upper = (imm + 0x800) >> 12 if (imm & 0x800) else imm >> 12
    instrs = [utype(upper & 0xFFFFF, rd, LUI)]
    lower = imm & 0xFFF
    if lower:
        instrs.append(addi(rd, rd, lower))
    return instrs


def build_program():
    insns = []

    # Setup
    insns += li(t0, 4)              # loop counter
    insns += li(t1, 0x100)          # A base
    insns += li(t2, 0x140)          # B base
    insns += li(a0, 0)              # accumulator = 0

    loop_start = len(insns) * 4
    insns.append(lw(t3, t1, 0))     # A[0][k]
    insns.append(lw(t4, t2, 0))     # B[k][0]
    insns.append(mul(t5, t3, t4))   # multiply
    insns.append(add(a0, a0, t5))   # accumulate
    insns.append(addi(t1, t1, 4))   # A += 4
    insns.append(addi(t2, t2, 16))  # B += 16 (next row)
    insns.append(addi(t0, t0, -1))  # decrement counter
    bnez_off = loop_start - len(insns) * 4
    insns.append(bne(t0, zero, bnez_off))

    # Print result (a0 is already the result)
    insns += li(a7, 1)        # a7 = 1 (print_int syscall)
    insns.append(ecall())      # ecall: prints a0
    # Exit
    insns += li(a7, 93)        # a7 = 93 (exit syscall)
    insns.append(ecall())

    return insns


def build_matrices():
    """Generate A[4][4] (A[i][j]=i+j) and B[4][4] (B[i][j]=i-j) as 32-bit ints."""
    A = []
    B = []
    for i in range(4):
        for j in range(4):
            A.append(i + j)
            B.append(i - j)
    return A, B


def main():
    output_path = sys.argv[1] if len(sys.argv) > 1 else '/tmp/mat4.bin'

    insns = build_program()
    A, B = build_matrices()

    # Only write up to 0x200 (512 bytes) — enough for program + matrices
    mem_end = 0x200
    memory = bytearray(mem_end)

    # Write program at offset 0
    for i, insn in enumerate(insns):
        struct.pack_into('<I', memory, i * 4, insn)

    # Write matrix A at 0x100 (16 ints)
    for i, val in enumerate(A):
        struct.pack_into('<i', memory, 0x100 + i * 4, val)

    # Write matrix B at 0x140 (16 ints)
    for i, val in enumerate(B):
        struct.pack_into('<i', memory, 0x140 + i * 4, val)

    # Print info
    print(f"Program: {len(insns)} instructions at 0x000")
    print(f"Matrix A at 0x100: {A}")
    print(f"Matrix B at 0x140: {B}")
    print()

    # Compute expected: C[0][0] = sum_{k=0}^{3} A[0][k] * B[k][0]
    # A[0][k] = A[k] (first row), B[k][0] = B[k*4] (first column)
    expected = sum(A[k] * B[k * 4] for k in range(4))
    print(f"Expected C[0][0] = sum A[0][k]*B[k][0] = {expected}")
    print()

    print("Disassembly:")
    for i, insn in enumerate(insns):
        print(f"  {i*4:04x}: {insn:08x}")

    with open(output_path, 'wb') as f:
        f.write(memory)
    print(f"\nWrote {len(memory)} bytes (program at 0x0, data at 0x100/0x140) to {output_path}")


if __name__ == '__main__':
    main()
