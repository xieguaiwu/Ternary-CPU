#include "t20m_decoder.h"
#include <cstring>

namespace triton {

// Pack byte index → trit bit positions within the 3-byte pack
// Each trit is encoded in 2 bits in our internal representation
// 15 trits × 2 bits = 30 bits out of 24 bytes? No, that doesn't work.
// 
// Approach: The 3-byte instruction stores 15 trits in packed format.
// Each trit ranges 0/1/2, 15 trits = 3^15 ≈ 14.3M states.
// Storage: ceil(15 × log2(3) / 8) = ceil(15 × 1.585 / 8) = ceil(23.78/8) = 3 bytes.
// We decode by unpacking the 3-byte instruction using the same 5-trit→byte encoding.

// Helper: from 3-byte packed instruction, extract trit at position p (0-14, LSB=0)
static uint8_t extract_trit(const uint8_t* bytes, int p) {
    // We store trits in base-3 encoding packed into bytes
    // The 3 bytes represent a 24-bit value; we interpret it as a base-3 number with 15 digits
    // But that's complex. Simpler: use the same 5-trit→byte encoding (3 groups of 5 trits)
    int group = p / 5;      // which 5-trit group (0, 1, or 2)
    int pos_in_group = p % 5;
    uint8_t byte_val = bytes[group];
    // Extract trit from byte: byte_val = sum(trit[i] * 3^i)
    for (int i = 0; i < pos_in_group; ++i)
        byte_val /= 3;
    return byte_val % 3;  // 0, 1, or 2
}

uint64_t T20MDecoder::get_trits(uint64_t packed, int hi_trit, int lo_trit) {
    // Extract byte array from packed value (low 3 bytes)
    uint8_t bytes[3];
    bytes[0] = packed & 0xFF;
    bytes[1] = (packed >> 8) & 0xFF;
    bytes[2] = (packed >> 16) & 0xFF;

    // Build result value from trits
    uint64_t result = 0;
    int64_t mult = 1;
    for (int p = lo_trit; p <= hi_trit && p < TOTAL_TRITS; ++p) {
        uint8_t t = extract_trit(bytes, p);
        // Map internal (0/1/2) → (0/1/2) for bitfield extraction
        result += static_cast<uint64_t>(t) * mult;
        mult *= 3;
    }
    return result;
}

int64_t T20MDecoder::sign_extend_trit(uint64_t val, int trit_width) {
    // Convert raw base-3 encoding to balanced ternary signed integer.
    // The instruction field stores a balanced ternary value in base-3 encoding:
    //   raw = sum(enc_i * 3^i)  where enc_i ∈ {0,1,2} maps to {-1,0,+1}
    //   balanced = sum((enc_i - 1) * 3^i) = raw - (3^trit_width - 1)/2
    // Compute HALF_MAX = (3^trit_width - 1) / 2
    uint64_t half_max = 1;
    for (int i = 0; i < trit_width; ++i) half_max *= 3;
    half_max = (half_max - 1) / 2;
    return static_cast<int64_t>(val) - static_cast<int64_t>(half_max);
}

DecodedInsn T20MDecoder::decode(uint64_t raw_bits, uint64_t pc) {
    DecodedInsn insn{};
    insn.raw_bits = static_cast<uint32_t>(raw_bits & 0xFFFFFF);
    insn.isa = IsaType::T20M;
    insn.insn_bytes = 3;
    insn.format = InsnFormat::R_TYPE;

    // Extract opcode (5 trits at trit positions 10-14)
    insn.opcode = get_trits(raw_bits, 14, 10);

    // Decode based on opcode
    // Map T20M opcodes to instructions
    switch (insn.opcode) {
        // Arithmetic (opcodes 0-9)
        case 0:  insn.mnemonic = "ADD";  insn.rd = get_trits(raw_bits, 1, 0); insn.rs1 = get_trits(raw_bits, 9, 5); insn.rs2 = get_trits(raw_bits, 4, 2); break;
        case 1:  insn.mnemonic = "SUB";  insn.rd = get_trits(raw_bits, 1, 0); insn.rs1 = get_trits(raw_bits, 9, 5); insn.rs2 = get_trits(raw_bits, 4, 2); break;
        case 2:  insn.mnemonic = "MUL";  insn.rd = get_trits(raw_bits, 1, 0); insn.rs1 = get_trits(raw_bits, 9, 5); insn.rs2 = get_trits(raw_bits, 4, 2); break;
        case 3:  insn.mnemonic = "DIV";  insn.rd = get_trits(raw_bits, 1, 0); insn.rs1 = get_trits(raw_bits, 9, 5); insn.rs2 = get_trits(raw_bits, 4, 2); break;
        case 4:  insn.mnemonic = "MOD";  insn.rd = get_trits(raw_bits, 1, 0); insn.rs1 = get_trits(raw_bits, 9, 5); insn.rs2 = get_trits(raw_bits, 4, 2); break;
        case 5:  insn.mnemonic = "ABS";  insn.rd = get_trits(raw_bits, 1, 0); insn.rs1 = get_trits(raw_bits, 9, 5); break;
        case 6:  insn.mnemonic = "NEG";  insn.rd = get_trits(raw_bits, 1, 0); insn.rs1 = get_trits(raw_bits, 9, 5); break;
        case 7:  insn.mnemonic = "SIGN"; insn.rd = get_trits(raw_bits, 1, 0); insn.rs1 = get_trits(raw_bits, 9, 5); break;

        // Logical (opcodes 10-15)
        case 10: insn.mnemonic = "AND";  insn.rd = get_trits(raw_bits, 1, 0); insn.rs1 = get_trits(raw_bits, 9, 5); insn.rs2 = get_trits(raw_bits, 4, 2); break;
        case 11: insn.mnemonic = "OR";   insn.rd = get_trits(raw_bits, 1, 0); insn.rs1 = get_trits(raw_bits, 9, 5); insn.rs2 = get_trits(raw_bits, 4, 2); break;
        case 12: insn.mnemonic = "XOR";  insn.rd = get_trits(raw_bits, 1, 0); insn.rs1 = get_trits(raw_bits, 9, 5); insn.rs2 = get_trits(raw_bits, 4, 2); break;
        case 13: insn.mnemonic = "NOT";  insn.rd = get_trits(raw_bits, 1, 0); insn.rs1 = get_trits(raw_bits, 9, 5); break;
        case 14: insn.mnemonic = "NAND"; insn.rd = get_trits(raw_bits, 1, 0); insn.rs1 = get_trits(raw_bits, 9, 5); insn.rs2 = get_trits(raw_bits, 4, 2); break;
        case 15: insn.mnemonic = "NOR";  insn.rd = get_trits(raw_bits, 1, 0); insn.rs1 = get_trits(raw_bits, 9, 5); insn.rs2 = get_trits(raw_bits, 4, 2); break;

        // Shifts (opcodes 16-19)
        case 16: insn.mnemonic = "SLL";  insn.rd = get_trits(raw_bits, 1, 0); insn.rs1 = get_trits(raw_bits, 9, 5); insn.immediate = get_trits(raw_bits, 4, 2); insn.format = InsnFormat::I_TYPE; break;
        case 17: insn.mnemonic = "SRL";  insn.rd = get_trits(raw_bits, 1, 0); insn.rs1 = get_trits(raw_bits, 9, 5); insn.immediate = get_trits(raw_bits, 4, 2); insn.format = InsnFormat::I_TYPE; break;
        case 18: insn.mnemonic = "ROTL"; insn.rd = get_trits(raw_bits, 1, 0); insn.rs1 = get_trits(raw_bits, 9, 5); insn.immediate = get_trits(raw_bits, 4, 2); insn.format = InsnFormat::I_TYPE; break;
        case 19: insn.mnemonic = "ROTR"; insn.rd = get_trits(raw_bits, 1, 0); insn.rs1 = get_trits(raw_bits, 9, 5); insn.immediate = get_trits(raw_bits, 4, 2); insn.format = InsnFormat::I_TYPE; break;

        // Comparison (opcodes 20-23)
        case 20: insn.mnemonic = "CMPEQ"; insn.rd = get_trits(raw_bits, 1, 0); insn.rs1 = get_trits(raw_bits, 9, 5); insn.rs2 = get_trits(raw_bits, 4, 2); break;
        case 21: insn.mnemonic = "CMPLT"; insn.rd = get_trits(raw_bits, 1, 0); insn.rs1 = get_trits(raw_bits, 9, 5); insn.rs2 = get_trits(raw_bits, 4, 2); break;
        case 22: insn.mnemonic = "CMPLE"; insn.rd = get_trits(raw_bits, 1, 0); insn.rs1 = get_trits(raw_bits, 9, 5); insn.rs2 = get_trits(raw_bits, 4, 2); break;
        case 23: insn.mnemonic = "CMPNE"; insn.rd = get_trits(raw_bits, 1, 0); insn.rs1 = get_trits(raw_bits, 9, 5); insn.rs2 = get_trits(raw_bits, 4, 2); break;

        // Branch (opcodes 24-29)
        case 24: insn.mnemonic = "BEQ";  insn.format = InsnFormat::B_TYPE; insn.rs1 = get_trits(raw_bits, 9, 5); insn.rs2 = get_trits(raw_bits, 4, 2); insn.immediate = sign_extend_trit(get_trits(raw_bits, 1, 0), 2); break;
        case 25: insn.mnemonic = "BNE";  insn.format = InsnFormat::B_TYPE; insn.rs1 = get_trits(raw_bits, 9, 5); insn.rs2 = get_trits(raw_bits, 4, 2); insn.immediate = sign_extend_trit(get_trits(raw_bits, 1, 0), 2); break;
        case 26: insn.mnemonic = "BLT";  insn.format = InsnFormat::B_TYPE; insn.rs1 = get_trits(raw_bits, 9, 5); insn.rs2 = get_trits(raw_bits, 4, 2); insn.immediate = sign_extend_trit(get_trits(raw_bits, 1, 0), 2); break;
        case 27: insn.mnemonic = "BGE";  insn.format = InsnFormat::B_TYPE; insn.rs1 = get_trits(raw_bits, 9, 5); insn.rs2 = get_trits(raw_bits, 4, 2); insn.immediate = sign_extend_trit(get_trits(raw_bits, 1, 0), 2); break;
        case 28: insn.mnemonic = "JMP";  insn.format = InsnFormat::B_TYPE; insn.immediate = sign_extend_trit(get_trits(raw_bits, 1, 0), 2); break;
        case 29: insn.mnemonic = "JAL";  insn.format = InsnFormat::B_TYPE; insn.rd = get_trits(raw_bits, 1, 0); insn.immediate = sign_extend_trit(get_trits(raw_bits, 4, 2), 2); break;

        // Memory (opcodes 30-35)
        case 30: insn.mnemonic = "LD";   insn.format = InsnFormat::I_TYPE; insn.rd = get_trits(raw_bits, 1, 0); insn.rs1 = get_trits(raw_bits, 9, 5); insn.immediate = get_trits(raw_bits, 4, 2); break;
        case 31: insn.mnemonic = "ST";   insn.format = InsnFormat::S_TYPE; insn.rs1 = get_trits(raw_bits, 1, 0); insn.rs2 = get_trits(raw_bits, 9, 5); insn.immediate = get_trits(raw_bits, 4, 2); break;
        case 32: insn.mnemonic = "LDB";  insn.format = InsnFormat::I_TYPE; insn.rd = get_trits(raw_bits, 1, 0); insn.rs1 = get_trits(raw_bits, 9, 5); insn.immediate = get_trits(raw_bits, 4, 2); break;
        case 33: insn.mnemonic = "STB";  insn.format = InsnFormat::S_TYPE; insn.rs1 = get_trits(raw_bits, 1, 0); insn.rs2 = get_trits(raw_bits, 9, 5); insn.immediate = get_trits(raw_bits, 4, 2); break;
        case 34: insn.mnemonic = "PUSH"; insn.rs1 = get_trits(raw_bits, 9, 5); break;
        case 35: insn.mnemonic = "POP";  insn.rd = get_trits(raw_bits, 1, 0); break;

        // Control (opcodes 36-39)
        case 36: insn.mnemonic = "NOP";  break;
        case 37: insn.mnemonic = "HALT"; break;
        case 38: insn.mnemonic = "TRAP"; break;
        case 39: insn.mnemonic = "RTI";  break;

        // Other (opcodes 40-41)
        case 40: insn.mnemonic = "MOV";  insn.rd = get_trits(raw_bits, 1, 0); insn.rs1 = get_trits(raw_bits, 9, 5); break;
        case 41: insn.mnemonic = "SWAP"; insn.rd = get_trits(raw_bits, 1, 0); insn.rs1 = get_trits(raw_bits, 9, 5); insn.rs2 = get_trits(raw_bits, 4, 2); break;

        default:
            insn.is_valid = false;
            insn.mnemonic = "ILLEGAL";
            break;
    }

    return insn;
}

} // namespace triton
