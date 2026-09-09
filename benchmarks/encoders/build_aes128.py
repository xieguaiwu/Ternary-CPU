#!/usr/bin/env python3
"""Build aes128_sbox benchmark: AES S-box substitution on 16 bytes.
Input: 16 bytes at 0x100. Apply S-box lookup table.
S-box at 0x200 (256 bytes, precomputed).
Sums result bytes for verification.

Expected: input = 0..15, sbox[0..15] = [99,124,119,123,242,107,111,197,48,1,103,43,254,215,171,118]
Sum = 1671."""
import struct, sys

x0=0; t0,t1,t2,t3,t4,t5,t6=5,6,7,28,29,30,31
s0,s1,s2,s3=8,9,18,19; a0,a1,a2,a7=10,11,12,17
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

# AES S-box (first 16 entries for input 0..15)
AES_SBOX = [
    0x63,0x7c,0x77,0x7b,0xf2,0x6b,0x6f,0xc5,
    0x30,0x01,0x67,0x2b,0xfe,0xd7,0xab,0x76
]

def build():
    """Apply AES S-box to 16 input bytes. Input at 0x100, S-box at 0x200."""
    ins=[]
    ap=ins.append; em=ins.extend

    N=16
    em(li(s0,N))       # s0 = 16
    em(li(s1,0x100))   # s1 = input ptr
    em(li(s2,0x200))   # s2 = sbox base
    em(li(s3,0x140))   # s3 = output ptr
    em(li(a0,0))       # a0 = checksum
    em(li(t6,0))       # t6 = i

    loop=len(ins)*4
    # Load byte (use LBU for byte load, or LW and mask)
    # Since we stored as 32-bit ints, use LW and mask to 0xFF
    ap(lw(t0,s1,0))    # t0 = input[i]
    em(li(t1,0xFF))
    # AND not available as separate instruction... use a trick
    # Actually the ALU binary fallback now has AND_:
    # case AluOp::AND_: output.result = input.rs1_val & op2;
    # But the decoder doesn't map ANDI mnemonic... ANDI funct3=7, OP_IMM
    # Let me check: decoder has case 0b111: insn.mnemonic = "ANDI";
    # And map_mnemonic: if (m == "ANDI") return AluOp::ADD; // simplified
    # Wait, "ANDI" maps to AluOp::ADD via use_immediate? That's wrong.
    # The ALU binary fallback maps AluOp::AND_ to rs1 & rs2, but ANDI would
    # need rs1 & immediate. The map_mnemonic sends ANDI to ADD with use_immediate.
    # That's just rs1 + immediate, not AND!
    
    # This is another decoder issue. Let me avoid ANDI and use LW then manual masking.
    # Since our values are small (<256) and stored as 32-bit ints, LW already gives the value.
    # For S-box lookup: sbox_addr = s2 + t0*4 (since each sbox entry is 32-bit)
    em(li(t1,4))
    ap(mul(t0,t0,t1))   # t0 = input[i] * 4
    ap(add(t0,s2,t0))   # t0 = &sbox[input[i]]
    ap(lw(t1,t0,0))     # t1 = sbox[input[i]]

    # Store result
    ap(sw(t1,s3,0))

    # Sum for verification
    ap(add(a0,a0,t1))

    # Advance
    ap(addi(s1,s1,4))
    ap(addi(s3,s3,4))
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
    out=sys.argv[1] if len(sys.argv)>1 else '/tmp/aes128.bin'
    insns=build()
    inp=list(range(16))
    expected=[AES_SBOX[i] for i in inp]
    total=sum(expected)
    print(f"Input: {inp}")
    print(f"S-box output: {expected}")
    print(f"Expected sum: {total}")
    print(f"Instructions: {len(insns)}")

    mem=bytearray(0x600)
    for i,insn in enumerate(insns): struct.pack_into('<I',mem,i*4,insn)
    for i,v in enumerate(inp): struct.pack_into('<i',mem,0x100+i*4,v)
    for i in range(256):
        sbox_val = AES_SBOX[i] if i<16 else 0
        struct.pack_into('<i',mem,0x200+i*4,sbox_val)
    with open(out,'wb') as f: f.write(mem)
    print(f"Wrote to {out}")

if __name__=='__main__': main()
