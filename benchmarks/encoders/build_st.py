#!/usr/bin/env python3
"""Build st (stream triad) benchmark: a[i] = b[i] + c[i] * scalar, i=0..15.
b[i]=i, c[i]=i+1, scalar=3. Sums result for verification. Expected sum = 1360."""
import struct, sys

x0=0; t0,t1,t2,t3,t4,t5,t6=5,6,7,28,29,30,31
s0,s1,s2,s3,s4,s5=8,9,18,19,20,21; a0,a1,a2,a7=10,11,12,17
OP_IMM,OP,LUI,BRANCH,LOAD,STORE,SYSTEM=0x13,0x33,0x37,0x63,0x03,0x23,0x73

def it(imm,rs1,f3,rd,op): return ((imm&0xFFF)<<20)|((rs1&0x1F)<<15)|((f3&7)<<12)|((rd&0x1F)<<7)|op
def rt(f7,rs2,rs1,f3,rd,op): return ((f7&0x7F)<<25)|((rs2&0x1F)<<20)|((rs1&0x1F)<<15)|((f3&7)<<12)|((rd&0x1F)<<7)|op
def bt(off,rs2,rs1,f3,op):
    imm=off&0x1FFF
    if imm&0x1000: imm|=~0x1FFF
    return ((imm>>12)&1)<<31|((imm>>5)&0x3F)<<25|((rs2&0x1F)<<20)|((rs1&0x1F)<<15)|((f3&7)<<12)|((imm>>1)&0xF)<<8|((imm>>11)&1)<<7|op
def st(off,rs2,rs1,f3,op):
    imm=off&0xFFF; return ((imm>>5)&0x7F)<<25|((rs2&0x1F)<<20)|((rs1&0x1F)<<15)|((f3&7)<<12)|((imm&0x1F)<<7)|op
def ut(imm20,rd,op): return ((imm20&0xFFFFF)<<12)|((rd&0x1F)<<7)|op

def addi(rd,rs1,imm): return it(imm&0xFFF,rs1,0,rd,OP_IMM)
def add(rd,rs1,rs2):  return rt(0,rs2,rs1,0,rd,OP)
def mul(rd,rs1,rs2):  return rt(1,rs2,rs1,0,rd,OP)
def lw(rd,rs1,off):   return it(off&0xFFF,rs1,2,rd,LOAD)
def sw(rs2,rs1,off):  return st(off,rs2,rs1,2,STORE)
def bne(rs1,rs2,off): return bt(off,rs2,rs1,1,BRANCH)
def ecall():          return it(0,0,0,0,SYSTEM)

def li(rd,imm):
    if -2048<=imm<2048: return [addi(rd,x0,imm)]
    up=(imm+0x800)>>12 if imm&0x800 else imm>>12
    ins=[ut(up&0xFFFFF,rd,LUI)]
    lo=imm&0xFFF
    if lo: ins.append(addi(rd,rd,lo))
    return ins

def build():
    ins=[]
    N=16; SCALAR=3; LEN=N*4
    # s0 = N, s1 = &b, s2 = &c, s3 = &a, s4 = scalar, s5 = sum
    ins+=li(s0,N)
    ins+=li(s1,0x100)
    ins+=li(s2,0x140)
    ins+=li(s3,0x180)
    ins+=li(s4,SCALAR)
    ins+=li(s5,0)
    # t6 = loop index
    ins+=li(t6,0)
    loop=len(ins)*4
    # b[i]
    ins.append(lw(t0,s1,0))
    # c[i]
    ins.append(lw(t1,s2,0))
    # c[i] * scalar
    ins.append(mul(t1,t1,s4))
    # a[i] = b[i] + c[i]*scalar
    ins.append(add(t2,t0,t1))
    ins.append(sw(t2,s3,0))
    # sum += a[i]
    ins.append(add(s5,s5,t2))
    # advance pointers
    ins.append(addi(s1,s1,4))
    ins.append(addi(s2,s2,4))
    ins.append(addi(s3,s3,4))
    # i++, loop
    ins.append(addi(t6,t6,1))
    off=loop-len(ins)*4
    ins.append(bne(t6,s0,off))
    # print sum
    ins.append(add(a0,x0,s5))
    ins+=li(a7,1)
    ins.append(ecall())
    ins+=li(a7,93)
    ins.append(ecall())
    return ins

def main():
    out=sys.argv[1] if len(sys.argv)>1 else '/tmp/st.bin'
    insns=build()
    B=[i for i in range(16)]; C=[i+1 for i in range(16)]; SC=3
    A=[B[i]+C[i]*SC for i in range(16)]
    total=sum(A)
    print(f"b={B}"); print(f"c={C}"); print(f"a=b+c*{SC}={A}"); print(f"Expected sum={total}")

    mem=bytearray(0x400)
    for i,insn in enumerate(insns): struct.pack_into('<I',mem,i*4,insn)
    for i,v in enumerate(B): struct.pack_into('<i',mem,0x100+i*4,v)
    for i,v in enumerate(C): struct.pack_into('<i',mem,0x140+i*4,v)
    with open(out,'wb') as f: f.write(mem)
    print(f"Wrote {len(insns)} insns to {out}")

if __name__=='__main__': main()
