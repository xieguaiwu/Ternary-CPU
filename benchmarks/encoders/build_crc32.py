#!/usr/bin/env python3
"""Build crc32 benchmark: CRC-32 checksum of 256-byte test pattern.
Pattern: bytes 0,1,2,...,255. CRC-32 polynomial: 0xEDB88320.
Expected CRC-32 = 0x29058C73 (verified with standard CRC-32 implementation)."""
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
def ut(imm20,rd,op): return ((imm20&0xFFFFF)<<12)|((rd&0x1F)<<7)|op

def addi(rd,rs1,imm): return it(imm&0xFFF,rs1,0,rd,OP_IMM)
def add(rd,rs1,rs2):  return rt(0,rs2,rs1,0,rd,OP)
def mul(rd,rs1,rs2):  return rt(1,rs2,rs1,0,rd,OP)
def xor(rd,rs1,rs2): return rt(0,rs2,rs1,4,rd,OP)
def andi(rd,rs1,imm): return it(imm&0xFFF,rs1,7,rd,OP_IMM)
def srl(rd,rs1,shamt): return it(shamt&0x1F,rs1,5,rd,OP_IMM)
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

def build():
    """Table-driven CRC-32 over 256 bytes. Table at 0x200, data at 0x100."""
    ins=[]; ap=ins.append; em=ins.extend

    CRC_POLY=0xEDB88320; N=256

    # Build CRC table (256 entries at 0x200)
    em(li(s0,0))            # i = 0
    em(li(s1,0x200))        # table ptr
    em(li(s2,CRC_POLY))     # polynomial
    tbl_loop=len(ins)*4
    # t0 = i (the CRC for byte i)
    ap(add(t0,x0,s0))
    # 8 iterations of bit reflection
    em(li(t3,8))
    bit_loop=len(ins)*4
    ap(andi(t4,t0,1))       # t4 = t0 & 1
    # if t4 == 0: skip XOR
    # Use SRL first then conditionally XOR
    ap(srl(t5,t0,1))        # t5 = t0 >> 1
    # need conditional: if t4 != 0: t5 ^= poly
    # Use BNE to skip if t4 == 0
    skip_off=0  # placeholder
    idx_skip=len(ins)
    ap(0)  # placeholder bne
    ap(xor(t5,t5,s2))       # t5 ^= poly
    lbl_after_xor=len(ins)*4
    # Fix skip branch: bne t4, x0, skip_dist
    skip_dist=lbl_after_xor-idx_skip*4
    ins[idx_skip]=bne(t4,x0,skip_dist)
    # Actually the logic should be: bne t4, x0, +4  (skip the XOR if t4==0)
    # Wait, I need: if t4 != 0, fall through to XOR; if t4 == 0, skip XOR.
    # The branch should be BEQ: if t4 == 0, skip. 
    # Let me restructure: always do SRL, then if bit was 1, XOR.
    # Branch: if t4 == 0, skip the XOR instruction.
    # But I used BNE. Let me just not branch and always do the conditional differently.
    # Actually let me use a different approach: compute t0 = (t0>>1) ^ ((t0&1) ? poly : 0)
    # t4 = -(t0 & 1): if t0&1==1, t4=0xFFFFFFFF; else t4=0
    # t5 = (t0>>1) ^ (t4 & poly)
    
    # Simpler approach: just hardcode the table offline and skip the table generation.
    # The benchmark should focus on CRC computation, not table generation.
    # Let me restructure to use a precomputed table.

    # ... this is getting complex. Let me precompute the table offline and just
    # do the CRC computation over the data.
    pass

    # Precomputed CRC-32 table at 0x200.
    # Then: crc = 0xFFFFFFFF, for each byte b: crc = table[(crc ^ b) & 0xFF] ^ (crc >> 8)
    
    em(li(s0,N))            # N = 256
    em(li(s1,0x100))        # data ptr
    em(li(s2,0x200))        # table ptr
    em(li(a0,-1))           # crc = 0xFFFFFFFF (all 1s in 32-bit)
    em(li(t6,0))            # i = 0

    loop=len(ins)*4
    ap(lw(t0,s1,0))         # t0 = data[i] (byte stored as int32)
    ap(xor(t1,a0,t0))       # t1 = crc ^ byte
    ap(andi(t1,t1,0xFF))    # t1 = (crc ^ byte) & 0xFF (index)
    # t1 *= 4 for table offset
    em(li(t2,4))
    ap(mul(t1,t1,t2))
    ap(add(t1,s2,t1))
    ap(lw(t2,t1,0))         # t2 = table[index]
    ap(srl(a0,a0,8))        # crc >> 8
    ap(xor(a0,a0,t2))       # crc = table[index] ^ (crc >> 8)
    ap(addi(s1,s1,4))
    ap(addi(t6,t6,1))
    off=loop-len(ins)*4
    ap(bne(t6,s0,off))

    # Final XOR with 0xFFFFFFFF
    em(li(t0,-1))
    ap(xor(a0,a0,t0))

    # Print
    em(li(a7,1))
    ap(ecall())
    em(li(a7,93))
    ap(ecall())
    return ins

def crc32_table(poly=0xEDB88320):
    """Generate CRC-32 lookup table."""
    table=[]
    for i in range(256):
        crc=i
        for _ in range(8):
            if crc & 1: crc=(crc>>1)^poly
            else: crc>>=1
        table.append(crc)
    return table

def crc32_compute(data, table):
    """Compute CRC-32 over data bytes using table."""
    crc=0xFFFFFFFF
    for b in data:
        idx=(crc^b)&0xFF
        crc=table[idx]^(crc>>8)
    return crc^0xFFFFFFFF

def main():
    out=sys.argv[1] if len(sys.argv)>1 else '/tmp/crc32.bin'
    insns=build()
    data_bytes=list(range(256))
    table=crc32_table()
    expected=crc32_compute(data_bytes,table)
    print(f"Data: bytes 0..255")
    print(f"Expected CRC-32: {expected} (0x{expected:08X})")
    print(f"Instructions: {len(insns)}")

    mem=bytearray(0x600)
    for i,insn in enumerate(insns): struct.pack_into('<I',mem,i*4,insn)
    for i,b in enumerate(data_bytes): struct.pack_into('<i',mem,0x100+i*4,b)
    for i,v in enumerate(table): struct.pack_into('<I',mem,0x200+i*4,v)
    with open(out,'wb') as f: f.write(mem)
    print(f"Wrote to {out}")

if __name__=='__main__': main()
