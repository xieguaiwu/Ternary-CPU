#!/usr/bin/env python3
"""
Build mat4_full benchmark: full 4x4 matrix multiplication C = A*B.
A[i][j]=i+j, B[i][j]=i-j. Sums all C elements for verification.

Uses nested loops i/j/k. Expected total sum = 56.
"""
import struct, sys

x0, ra = 0, 1
t0, t1, t2, t3, t4, t5, t6 = 5, 6, 7, 28, 29, 30, 31
s0, s1, s2, s3, s4, s5 = 8, 9, 18, 19, 20, 21
a0, a1, a2, a3, a4, a5, a6, a7 = 10, 11, 12, 13, 14, 15, 16, 17
N = 4

OP_IMM, OP, LUI, BRANCH, LOAD, STORE, SYSTEM = 0x13, 0x33, 0x37, 0x63, 0x03, 0x23, 0x73
F3_ADD, F3_SLT, F3_SLL = 0, 2, 1

def itype(imm, rs1, f3, rd, op): return ((imm&0xFFF)<<20)|((rs1&0x1F)<<15)|((f3&7)<<12)|((rd&0x1F)<<7)|op
def rtype(f7, rs2, rs1, f3, rd, op): return ((f7&0x7F)<<25)|((rs2&0x1F)<<20)|((rs1&0x1F)<<15)|((f3&7)<<12)|((rd&0x1F)<<7)|op
def btype(off, rs2, rs1, f3, op):
    imm = off & 0x1FFF
    if imm & 0x1000: imm |= ~0x1FFF
    return ((imm>>12)&1)<<31|((imm>>5)&0x3F)<<25|((rs2&0x1F)<<20)|((rs1&0x1F)<<15)|((f3&7)<<12)|((imm>>1)&0xF)<<8|((imm>>11)&1)<<7|op
def stype(off, rs2, rs1, f3, op):
    imm=off&0xFFF; return ((imm>>5)&0x7F)<<25|((rs2&0x1F)<<20)|((rs1&0x1F)<<15)|((f3&7)<<12)|((imm&0x1F)<<7)|op
def utype(imm20, rd, op): return ((imm20&0xFFFFF)<<12)|((rd&0x1F)<<7)|op

def addi(rd, rs1, imm): return itype(imm&0xFFF, rs1, F3_ADD, rd, OP_IMM)
def add(rd, rs1, rs2):  return rtype(0, rs2, rs1, F3_ADD, rd, OP)
def sub(rd, rs1, rs2):  return rtype(0x20, rs2, rs1, F3_ADD, rd, OP)
def mul(rd, rs1, rs2):  return rtype(1, rs2, rs1, F3_ADD, rd, OP)
def lw(rd, rs1, off):   return itype(off&0xFFF, rs1, F3_SLT, rd, LOAD)
def sw(rs2, rs1, off):  return stype(off, rs2, rs1, F3_SLT, STORE)
def bne(rs1, rs2, off): return btype(off, rs2, rs1, F3_SLL, BRANCH)
def ecall():            return itype(0,0,0,0,SYSTEM)

def li(rd, imm):
    if -2048 <= imm < 2048: return [addi(rd, x0, imm)]
    upper = (imm+0x800)>>12 if imm&0x800 else imm>>12
    ins = [utype(upper&0xFFFFF, rd, LUI)]
    lo = imm & 0xFFF
    if lo: ins.append(addi(rd, rd, lo))
    return ins


def build():
    ins = []
    em = ins.extend
    ap = ins.append

    # s0 = N (4)
    em(li(s0, N))
    # s1 = &C start (0x180) — final write pointer
    em(li(s1, 0x180))
    # s5 = total sum accumulator
    em(li(s5, 0))

    # i loop (s2 = i)
    em(li(s2, 0))
    lbl_i = len(ins)*4

    # j loop (s3 = j)
    em(li(s3, 0))
    lbl_j = len(ins)*4

    # a0 = C[i][j] accumulator
    em(li(a0, 0))

    # k loop (s4 = k)
    em(li(s4, 0))
    lbl_k = len(ins)*4

    # Compute &A[i][k] = 0x100 + i*16 + k*4
    # t0 = i * 16
    em(li(t0, 16))
    ap(mul(t0, s2, t0))
    # t1 = k * 4
    em(li(t1, 4))
    ap(mul(t1, s4, t1))
    ap(add(t0, t0, t1))
    em(li(t1, 0x100))
    ap(add(t0, t0, t1))
    ap(lw(t0, t0, 0))   # t0 = A[i][k]

    # Compute &B[k][j] = 0x140 + k*16 + j*4
    em(li(t1, 16))
    ap(mul(t1, s4, t1))
    em(li(t2, 4))
    ap(mul(t2, s3, t2))
    ap(add(t1, t1, t2))
    em(li(t2, 0x140))
    ap(add(t1, t1, t2))
    ap(lw(t1, t1, 0))   # t1 = B[k][j]

    # a0 += t0 * t1
    ap(mul(t2, t0, t1))
    ap(add(a0, a0, t2))

    # k++, loop
    ap(addi(s4, s4, 1))
    k_off = lbl_k - len(ins)*4
    ap(bne(s4, s0, k_off))

    # Store C[i][j] = a0 at s1
    ap(sw(a0, s1, 0))
    # s5 += a0
    ap(add(s5, s5, a0))
    # s1 += 4
    ap(addi(s1, s1, 4))

    # j++, loop
    ap(addi(s3, s3, 1))
    j_off = lbl_j - len(ins)*4
    ap(bne(s3, s0, j_off))

    # i++, loop
    ap(addi(s2, s2, 1))
    i_off = lbl_i - len(ins)*4
    ap(bne(s2, s0, i_off))

    # Print total sum
    ap(add(a0, x0, s5))
    em(li(a7, 1))
    ap(ecall())

    # Exit
    em(li(a7, 93))
    ap(ecall())

    return ins


def main():
    out = sys.argv[1] if len(sys.argv) > 1 else '/tmp/mat4_full.bin'
    insns = build()
    n = N
    A = [i+j for i in range(n) for j in range(n)]
    B = [i-j for i in range(n) for j in range(n)]
    C = [[sum(A[i*n+k]*B[k*n+j] for k in range(n)) for j in range(n)] for i in range(n)]
    total = sum(sum(r) for r in C)

    print(f"A rows: {[A[i*n:i*n+n] for i in range(n)]}")
    print(f"B rows: {[B[i*n:i*n+n] for i in range(n)]}")
    print(f"C rows: {C}")
    print(f"Expected total sum: {total}")
    print(f"Instructions: {len(insns)} ({len(insns)*4} bytes)")

    mem = bytearray(0x400)
    for i, insn in enumerate(insns):
        struct.pack_into('<I', mem, i*4, insn)
    for i, v in enumerate(A):
        struct.pack_into('<i', mem, 0x100+i*4, v)
    for i, v in enumerate(B):
        struct.pack_into('<i', mem, 0x140+i*4, v)

    with open(out, 'wb') as f:
        f.write(mem)
    print(f"Wrote to {out}")


if __name__ == '__main__':
    main()
