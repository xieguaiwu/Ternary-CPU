#include <iostream>
#include <cassert>
#include "isa/insn.h"
#include "isa/rv32i_decoder.h"
#include "isa/t20m_decoder.h"
#include "isa/t27m_decoder.h"

using namespace triton;

int main() {
    int failures = 0;
    int tests = 0;

    // Test 1: RV32I ADD
    {
        tests++;
        RV32IDecoder dec;
        // ADD x1, x2, x3: 0x003100b3
        // opcode=0110011, rd=00001, funct3=000, rs1=00010, rs2=00011, funct7=0000000
        // = 0x003100b3
        auto insn = dec.decode(0x003100b3, 0);
        if (!insn.is_valid || insn.mnemonic != "ADD" ||
            insn.rd != 1 || insn.rs1 != 2 || insn.rs2 != 3) {
            std::cerr << "FAIL: RV32I ADD decode\n";
            failures++;
        }
    }

    // Test 2: RV32I ADDI
    {
        tests++;
        RV32IDecoder dec;
        // ADDI x1, x2, 42: imm=42, rs1=00010, funct3=000, rd=00001, opcode=0010011
        // 42 = 0x02A, so: 0x02A10093 (but need to check bit layout)
        // imm[11:0]=0x02A, rs1=00010=2, funct3=000, rd=00001=1, opcode=0010011
        // = 0x02A10093
        auto insn = dec.decode(0x02A10093, 0);
        if (!insn.is_valid || insn.mnemonic != "ADDI" ||
            insn.immediate != 42) {
            std::cerr << "FAIL: RV32I ADDI decode, imm=" << insn.immediate << "\n";
            failures++;
        }
    }

    // Test 3: RV32I JAL
    {
        tests++;
        RV32IDecoder dec;
        // JAL x0, 0x100: 0x0800006F? Let's check
        // imm[20]=0, imm[10:1]=0x80, imm[11]=0, imm[19:12]=0, rd=00000, opcode=1101111
        // Actually let's just test a well-known encoding
        // JAL x0, 0 → 0x0000006F
        auto insn = dec.decode(0x0000006F, 0);
        if (!insn.is_valid || insn.mnemonic != "JAL") {
            std::cerr << "FAIL: RV32I JAL decode\n";
            failures++;
        }
    }

    // Test 4: T20M ADD
    {
        tests++;
        T20MDecoder dec;
        // T20M ADD: opcode=0, rs1=1, rs2=2, rd=3
        // Packed instruction: 15 trits stored in 3 bytes via 5-trit→byte encoding
        // Bit layout (LSB trit first):
        //   trits[0:1] = rd = 3  → base-3: 3 = 0*1 + 1*3  → trits[0]=0, trits[1]=1
        //   trits[2:4] = rs2 = 2 → base-3: 2 = 2*1 + 0*3 + 0*9 → trits[2]=2, trits[3]=0, trits[4]=0
        //   trits[5:9] = rs1 = 1 → base-3: 1 = 1*1 + ... → trits[5]=1, trits[6-9]=0
        //   trits[10:14] = opcode = 0 → all zero
        // Group 0 (trits 0-4): 0 + 3*1 + 9*2 + 27*0 + 81*0 = 21
        // Group 1 (trits 5-9): 1 + 3*0 + 9*0 + 27*0 + 81*0 = 1  
        // Group 2 (trits 10-14): all zero = 0
        // Packed bytes: [21, 1, 0] → little-endian uint64 = 0x000115
        auto insn = dec.decode(0x000115, 0);
        if (!insn.is_valid || insn.mnemonic != "ADD" ||
            insn.rd != 3 || insn.rs1 != 1) {
            std::cerr << "FAIL: T20M ADD decode, got " << insn.mnemonic
                      << " rd=" << insn.rd << " rs1=" << insn.rs1 << "\n";
            failures++;
        }
    }

    std::cout << "\n=== Decoder Tests ===\n";
    std::cout << "Passed: " << (tests - failures) << "/" << tests << "\n";
    if (failures > 0) {
        std::cout << "FAILURES: " << failures << "\n";
    }
    return failures > 0 ? 1 : 0;
}
