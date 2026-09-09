#include "t27m_decoder.h"

namespace triton {

static uint8_t extract_trit_27(const uint8_t* bytes, int p) {
    // 18 trits packed into 4 bytes
    // We use the 5-trit→byte encoding: 18 trits = 3 groups of 5 + 1 group of 3
    // But for simplicity, use the same approach: bytes store base-3 encoding
    // where each byte holds 5 trits (243 states)
    // 18 trits → 4 groups (5+5+5+3), last group uses 3^3=27 states
    int total_trits_before = 0;
    int group_bytes = 0;
    int group = 0;

    if (p < 5)       { group = 0; total_trits_before = 0; }
    else if (p < 10) { group = 1; total_trits_before = 5; }
    else if (p < 15) { group = 2; total_trits_before = 10; }
    else             { group = 3; total_trits_before = 15; }

    int pos_in_group = p - total_trits_before;
    uint8_t byte_val = bytes[group];

    for (int i = 0; i < pos_in_group; ++i)
        byte_val /= 3;
    return byte_val % 3;
}

uint64_t T27MDecoder::get_trits(uint64_t packed, int hi_trit, int lo_trit) {
    uint8_t bytes[4];
    bytes[0] = packed & 0xFF;
    bytes[1] = (packed >> 8) & 0xFF;
    bytes[2] = (packed >> 16) & 0xFF;
    bytes[3] = (packed >> 24) & 0xFF;

    uint64_t result = 0;
    uint64_t mult = 1;
    for (int p = lo_trit; p <= hi_trit && p < TOTAL_TRITS; ++p) {
        uint8_t t = extract_trit_27(bytes, p);
        result += static_cast<uint64_t>(t) * mult;
        mult *= 3;
    }
    return result;
}

int64_t T27MDecoder::sign_extend_trit(uint64_t val, int trit_width) {
    // Same as T20MDecoder::sign_extend_trit.
    // Convert raw base-3 encoding to balanced ternary signed integer.
    uint64_t half_max = 1;
    for (int i = 0; i < trit_width; ++i) half_max *= 3;
    half_max = (half_max - 1) / 2;
    return static_cast<int64_t>(val) - static_cast<int64_t>(half_max);
}

DecodedInsn T27MDecoder::decode(uint64_t raw_bits, uint64_t pc) {
    DecodedInsn insn{};
    insn.raw_bits = static_cast<uint32_t>(raw_bits & 0xFFFFFFFF);
    insn.isa = IsaType::T27M;
    insn.insn_bytes = 4;
    insn.format = InsnFormat::R_TYPE;

    insn.opcode = get_trits(raw_bits, 17, 13);

    // T27M uses same opcode mapping as T20M but with wider fields
    switch (insn.opcode) {
        // Arithmetic
        case 0:  insn.mnemonic = "ADD";  insn.rd = get_trits(raw_bits, 3, 0); insn.rs1 = get_trits(raw_bits, 12, 8); insn.rs2 = get_trits(raw_bits, 7, 4); break;
        case 1:  insn.mnemonic = "SUB";  insn.rd = get_trits(raw_bits, 3, 0); insn.rs1 = get_trits(raw_bits, 12, 8); insn.rs2 = get_trits(raw_bits, 7, 4); break;
        case 2:  insn.mnemonic = "MUL";  insn.rd = get_trits(raw_bits, 3, 0); insn.rs1 = get_trits(raw_bits, 12, 8); insn.rs2 = get_trits(raw_bits, 7, 4); break;
        case 3:  insn.mnemonic = "DIV";  insn.rd = get_trits(raw_bits, 3, 0); insn.rs1 = get_trits(raw_bits, 12, 8); insn.rs2 = get_trits(raw_bits, 7, 4); break;
        case 4:  insn.mnemonic = "MOD";  insn.rd = get_trits(raw_bits, 3, 0); insn.rs1 = get_trits(raw_bits, 12, 8); insn.rs2 = get_trits(raw_bits, 7, 4); break;
        case 5:  insn.mnemonic = "ABS";  insn.rd = get_trits(raw_bits, 3, 0); insn.rs1 = get_trits(raw_bits, 12, 8); break;
        case 6:  insn.mnemonic = "NEG";  insn.rd = get_trits(raw_bits, 3, 0); insn.rs1 = get_trits(raw_bits, 12, 8); break;
        case 7:  insn.mnemonic = "SIGN"; insn.rd = get_trits(raw_bits, 3, 0); insn.rs1 = get_trits(raw_bits, 12, 8); break;

        // Logical
        case 10: insn.mnemonic = "AND";  insn.rd = get_trits(raw_bits, 3, 0); insn.rs1 = get_trits(raw_bits, 12, 8); insn.rs2 = get_trits(raw_bits, 7, 4); break;
        case 11: insn.mnemonic = "OR";   insn.rd = get_trits(raw_bits, 3, 0); insn.rs1 = get_trits(raw_bits, 12, 8); insn.rs2 = get_trits(raw_bits, 7, 4); break;
        case 12: insn.mnemonic = "XOR";  insn.rd = get_trits(raw_bits, 3, 0); insn.rs1 = get_trits(raw_bits, 12, 8); insn.rs2 = get_trits(raw_bits, 7, 4); break;
        case 13: insn.mnemonic = "NOT";  insn.rd = get_trits(raw_bits, 3, 0); insn.rs1 = get_trits(raw_bits, 12, 8); break;
        case 14: insn.mnemonic = "NAND"; insn.rd = get_trits(raw_bits, 3, 0); insn.rs1 = get_trits(raw_bits, 12, 8); insn.rs2 = get_trits(raw_bits, 7, 4); break;
        case 15: insn.mnemonic = "NOR";  insn.rd = get_trits(raw_bits, 3, 0); insn.rs1 = get_trits(raw_bits, 12, 8); insn.rs2 = get_trits(raw_bits, 7, 4); break;

        // Shifts
        case 16: insn.mnemonic = "SLL";  insn.format = InsnFormat::I_TYPE; insn.rd = get_trits(raw_bits, 3, 0); insn.rs1 = get_trits(raw_bits, 12, 8); insn.immediate = get_trits(raw_bits, 7, 4); break;
        case 17: insn.mnemonic = "SRL";  insn.format = InsnFormat::I_TYPE; insn.rd = get_trits(raw_bits, 3, 0); insn.rs1 = get_trits(raw_bits, 12, 8); insn.immediate = get_trits(raw_bits, 7, 4); break;
        case 18: insn.mnemonic = "ROTL"; insn.format = InsnFormat::I_TYPE; insn.rd = get_trits(raw_bits, 3, 0); insn.rs1 = get_trits(raw_bits, 12, 8); insn.immediate = get_trits(raw_bits, 7, 4); break;
        case 19: insn.mnemonic = "ROTR"; insn.format = InsnFormat::I_TYPE; insn.rd = get_trits(raw_bits, 3, 0); insn.rs1 = get_trits(raw_bits, 12, 8); insn.immediate = get_trits(raw_bits, 7, 4); break;

        // Comparison
        case 20: insn.mnemonic = "CMPEQ"; insn.rd = get_trits(raw_bits, 3, 0); insn.rs1 = get_trits(raw_bits, 12, 8); insn.rs2 = get_trits(raw_bits, 7, 4); break;
        case 21: insn.mnemonic = "CMPLT"; insn.rd = get_trits(raw_bits, 3, 0); insn.rs1 = get_trits(raw_bits, 12, 8); insn.rs2 = get_trits(raw_bits, 7, 4); break;
        case 22: insn.mnemonic = "CMPLE"; insn.rd = get_trits(raw_bits, 3, 0); insn.rs1 = get_trits(raw_bits, 12, 8); insn.rs2 = get_trits(raw_bits, 7, 4); break;
        case 23: insn.mnemonic = "CMPNE"; insn.rd = get_trits(raw_bits, 3, 0); insn.rs1 = get_trits(raw_bits, 12, 8); insn.rs2 = get_trits(raw_bits, 7, 4); break;

        // Branch
        case 24: insn.mnemonic = "BEQ";  insn.format = InsnFormat::B_TYPE; insn.rs1 = get_trits(raw_bits, 12, 8); insn.rs2 = get_trits(raw_bits, 7, 4); insn.immediate = sign_extend_trit(get_trits(raw_bits, 3, 0), 4); break;
        case 25: insn.mnemonic = "BNE";  insn.format = InsnFormat::B_TYPE; insn.rs1 = get_trits(raw_bits, 12, 8); insn.rs2 = get_trits(raw_bits, 7, 4); insn.immediate = sign_extend_trit(get_trits(raw_bits, 3, 0), 4); break;
        case 26: insn.mnemonic = "BLT";  insn.format = InsnFormat::B_TYPE; insn.rs1 = get_trits(raw_bits, 12, 8); insn.rs2 = get_trits(raw_bits, 7, 4); insn.immediate = sign_extend_trit(get_trits(raw_bits, 3, 0), 4); break;
        case 27: insn.mnemonic = "BGE";  insn.format = InsnFormat::B_TYPE; insn.rs1 = get_trits(raw_bits, 12, 8); insn.rs2 = get_trits(raw_bits, 7, 4); insn.immediate = sign_extend_trit(get_trits(raw_bits, 3, 0), 4); break;
        case 28: insn.mnemonic = "JMP";  insn.format = InsnFormat::B_TYPE; insn.immediate = sign_extend_trit(get_trits(raw_bits, 3, 0), 4); break;
        case 29: insn.mnemonic = "JAL";  insn.format = InsnFormat::B_TYPE; insn.rd = get_trits(raw_bits, 3, 0); insn.immediate = sign_extend_trit(get_trits(raw_bits, 7, 4), 4); break;

        // Memory
        case 30: insn.mnemonic = "LD";   insn.format = InsnFormat::I_TYPE; insn.rd = get_trits(raw_bits, 3, 0); insn.rs1 = get_trits(raw_bits, 12, 8); insn.immediate = get_trits(raw_bits, 7, 4); break;
        case 31: insn.mnemonic = "ST";   insn.format = InsnFormat::S_TYPE; insn.rs1 = get_trits(raw_bits, 3, 0); insn.rs2 = get_trits(raw_bits, 12, 8); insn.immediate = get_trits(raw_bits, 7, 4); break;
        case 32: insn.mnemonic = "LDB";  insn.format = InsnFormat::I_TYPE; insn.rd = get_trits(raw_bits, 3, 0); insn.rs1 = get_trits(raw_bits, 12, 8); insn.immediate = get_trits(raw_bits, 7, 4); break;
        case 33: insn.mnemonic = "STB";  insn.format = InsnFormat::S_TYPE; insn.rs1 = get_trits(raw_bits, 3, 0); insn.rs2 = get_trits(raw_bits, 12, 8); insn.immediate = get_trits(raw_bits, 7, 4); break;
        case 34: insn.mnemonic = "PUSH"; insn.rs1 = get_trits(raw_bits, 12, 8); break;
        case 35: insn.mnemonic = "POP";  insn.rd = get_trits(raw_bits, 3, 0); break;

        // Control
        case 36: insn.mnemonic = "NOP";  break;
        case 37: insn.mnemonic = "HALT"; break;
        case 38: insn.mnemonic = "TRAP"; break;
        case 39: insn.mnemonic = "RTI";  break;

        // Other
        case 40: insn.mnemonic = "MOV";  insn.rd = get_trits(raw_bits, 3, 0); insn.rs1 = get_trits(raw_bits, 12, 8); break;
        case 41: insn.mnemonic = "SWAP"; insn.rd = get_trits(raw_bits, 3, 0); insn.rs1 = get_trits(raw_bits, 12, 8); insn.rs2 = get_trits(raw_bits, 7, 4); break;

        default:
            insn.is_valid = false;
            insn.mnemonic = "ILLEGAL";
            break;
    }

    return insn;
}

} // namespace triton
