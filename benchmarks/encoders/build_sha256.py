#!/usr/bin/env python3
"""Build sha256_simple benchmark: weighted checksum of 8 words.
Hash = sum_{i=0}^{7} word[i] * (i+1)  (mod 2^32)
Exercises MUL and ADD. Words: [0x6a09e667, 0xbb67ae85, ...] (SHA-256 IV).

Expected: compute offline for verification."""
import struct, sys

x0=0; t0,t1,t2,t3,t4,t5,t6=5,6,7,28,29,30,31
s0,s1,s2=8,9,18; a0,a1,a2,a7=10,11,12,17
OP_IMM,OP,LUI,BRANCH,LOAD,SYSTEM=0x13,0x33,0x37,0x63,0x03,0x73

def it(imm,rs1,f3,rd,op): return ((imm&0xFFF)<<20)|((rs1&0x1F)<<15)|((f3&7)<<12)|((rd&0x1F)<<7)|op
def rt(f7,rs2,rs1,f3,rd,op): return ((f7&0x7F)<<25)|((rs2&0x1F)<<20)|((rs1&0x1F)<<15)|((f3&7)<<12)|((rd&0x1F)<<7)|op
def bt(off,rs2,rs1,f3,op):
    imm=off&0x1FFF
    if imm&0x1000: imm|=~0x1FFF
    return ((imm>>12)&1)<<31|((imm>>5)&0x3F)<<25|((rs2&0x1F)<<20)|((rs1&0x1F)<<15)|((f3&7)<<12)|((imm>>1)&0xF)<<8|((imm>>11)&1)<<7|op
def ut(imm20,rd,op): return ((imm20&0xFFFFF)<<12)|((rd&0x1F)<<7)|op

def addi(rd,rs1,imm): return it(imm&0xFFF,rs1,0,rd,OP_IMM)
def add(rd,rs1,rs2):  return rt(0,rs2,rs1,0,rd,OP)
def mul(rd,rs1,rs2):  return rt(1,rs2,rs1,0,rd,OP)
def lw(rd,rs1,off):   return it(off&0xFFF,rs1,2,rd,LOAD)
def bne(rs1,rs2,off): return bt(off,rs2,rs1,1,BRANCH)
def ecall():          return it(0,0,0,0,SYSTEM)

def li(rd,imm):
    if -2048<=imm<2048: return [addi(rd,x0,imm)]
    up=(imm+0x800)>>12 if imm&0x800 else imm>>12
    ins=[ut(up&0xFFFFF,rd,LUI)]
    lo=imm&0xFFF
    if lo: ins.append(addi(rd,rd,lo))
    return ins

# SHA-256 initial hash values (first 8 words of IV)
SHA256_IV = [
    0x6a09e667, 0xbb67ae85, 0x3c6ef372, 0xa54ff53a,
    0x510e527f, 0x9b05688c, 0x1f83d9ab, 0x5be0cd19
]

def build():
    """Weighted sum: result = sum(word[i] * (i+1)) mod 2^32"""
    ins=[]
    ap=ins.append; em=ins.extend

    N=8
    em(li(s0,N))
    em(li(s1,0x100))    # s1 = &words
    em(li(a0,0))        # a0 = accumulator
    em(li(t6,0))        # t6 = i

    loop=len(ins)*4
    # Load word[i]
    ap(lw(t0,s1,0))     # t0 = word[i]
    # weight = i + 1
    ap(addi(t1,t6,1))   # t1 = i + 1
    # word[i] * weight
    ap(mul(t2,t0,t1))
    # accumulate
    ap(add(a0,a0,t2))
    # advance
    ap(addi(s1,s1,4))
    ap(addi(t6,t6,1))
    off=loop-len(ins)*4
    ap(bne(t6,s0,off))

    # Print sum
    em(li(a7,1))
    ap(ecall())
    em(li(a7,93))
    ap(ecall())
    return ins

def main():
    out=sys.argv[1] if len(sys.argv)>1 else '/tmp/sha256.bin'
    insns=build()
    words=SHA256_IV[:8]
    MASK32=0xFFFFFFFF
    total=sum(words[i]*(i+1) for i in range(8)) & MASK32
    print(f"Words: {[hex(w) for w in words]}")
    print(f"Expected weighted sum (mod 2^32): {total} (0x{total:08x})")
    print(f"Instructions: {len(insns)}")

    mem=bytearray(0x200)
    for i,insn in enumerate(insns): struct.pack_into('<I',mem,i*4,insn)
    for i,v in enumerate(words): struct.pack_into('<I',mem,0x100+i*4,v)
    with open(out,'wb') as f: f.write(mem)
    print(f"Wrote to {out}")

if __name__=='__main__': main()
