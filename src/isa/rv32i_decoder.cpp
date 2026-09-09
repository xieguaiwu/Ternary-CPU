#include "rv32i_decoder.h"
#include <cstring>

namespace triton {

DecodedInsn RV32IDecoder::decode(uint64_t raw_bits, uint64_t pc) {
    DecodedInsn insn{};
    insn.raw_bits = static_cast<uint32_t>(raw_bits);
    insn.isa = IsaType::RV32I;
    insn.insn_bytes = 4;

    uint64_t opcode = bits(raw_bits, 6, 0);
    insn.opcode = opcode;
    insn.rd = bits(raw_bits, 11, 7);
    insn.funct3 = bits(raw_bits, 14, 12);
    insn.rs1 = bits(raw_bits, 19, 15);
    insn.rs2 = bits(raw_bits, 24, 20);
    insn.funct7 = bits(raw_bits, 31, 25);

    switch (opcode) {
        case OP_LUI: {
            insn.format = InsnFormat::U_TYPE;
            insn.mnemonic = "LUI";
            insn.immediate = static_cast<int64_t>(bits(raw_bits, 31, 12)) << 12;
            break;
        }
        case OP_AUIPC: {
            insn.format = InsnFormat::U_TYPE;
            insn.mnemonic = "AUIPC";
            insn.immediate = static_cast<int64_t>(bits(raw_bits, 31, 12)) << 12;
            break;
        }
        case OP_JAL: {
            insn.format = InsnFormat::J_TYPE;
            insn.mnemonic = "JAL";
            uint64_t imm = 0;
            imm |= bit(raw_bits, 31) << 20;
            imm |= bits(raw_bits, 30, 21) << 1;
            imm |= bit(raw_bits, 20) << 11;
            imm |= bits(raw_bits, 19, 12) << 12;
            insn.immediate = sign_extend(imm, 21);
            break;
        }
        case OP_JALR: {
            insn.format = InsnFormat::I_TYPE;
            insn.mnemonic = "JALR";
            insn.immediate = sign_extend(bits(raw_bits, 31, 20), 12);
            break;
        }
        case OP_BRANCH: {
            insn.format = InsnFormat::B_TYPE;
            uint64_t imm = 0;
            imm |= bit(raw_bits, 31) << 12;
            imm |= bit(raw_bits, 7) << 11;
            imm |= bits(raw_bits, 30, 25) << 5;
            imm |= bits(raw_bits, 11, 8) << 1;
            insn.immediate = sign_extend(imm, 13);

            switch (insn.funct3) {
                case 0b000: insn.mnemonic = "BEQ";  break;
                case 0b001: insn.mnemonic = "BNE";  break;
                case 0b100: insn.mnemonic = "BLT";  break;
                case 0b101: insn.mnemonic = "BGE";  break;
                case 0b110: insn.mnemonic = "BLTU"; break;
                case 0b111: insn.mnemonic = "BGEU"; break;
                default:    insn.is_valid = false;   break;
            }
            break;
        }
        case OP_LOAD: {
            insn.format = InsnFormat::I_TYPE;
            insn.immediate = sign_extend(bits(raw_bits, 31, 20), 12);
            switch (insn.funct3) {
                case 0b000: insn.mnemonic = "LB";  break;
                case 0b001: insn.mnemonic = "LH";  break;
                case 0b010: insn.mnemonic = "LW";  break;
                case 0b100: insn.mnemonic = "LBU"; break;
                case 0b101: insn.mnemonic = "LHU"; break;
                default:    insn.is_valid = false;  break;
            }
            break;
        }
        case OP_STORE: {
            insn.format = InsnFormat::S_TYPE;
            insn.immediate = sign_extend(
                (bits(raw_bits, 31, 25) << 5) | bits(raw_bits, 11, 7), 12);
            switch (insn.funct3) {
                case 0b000: insn.mnemonic = "SB"; break;
                case 0b001: insn.mnemonic = "SH"; break;
                case 0b010: insn.mnemonic = "SW"; break;
                default:    insn.is_valid = false; break;
            }
            break;
        }
        case OP_OP_IMM: {
            insn.format = InsnFormat::I_TYPE;
            insn.immediate = sign_extend(bits(raw_bits, 31, 20), 12);
            uint64_t shamt = bits(raw_bits, 24, 20);
            switch (insn.funct3) {
                case 0b000: insn.mnemonic = "ADDI";  break;
                case 0b001: insn.mnemonic = "SLLI";  break;
                case 0b010: insn.mnemonic = "SLTI";  break;
                case 0b011: insn.mnemonic = "SLTIU"; break;
                case 0b100: insn.mnemonic = "XORI";  break;
                case 0b101:
                    insn.mnemonic = (bits(raw_bits, 31, 26) == 0b000000) ? "SRLI" : "SRAI";
                    break;
                case 0b110: insn.mnemonic = "ORI";   break;
                case 0b111: insn.mnemonic = "ANDI";  break;
                default:    insn.is_valid = false;    break;
            }
            break;
        }
        case OP_OP: {
            insn.format = InsnFormat::R_TYPE;
            switch (insn.funct3) {
                case 0b000:
                    insn.mnemonic = (insn.funct7 == 0b0000000) ? "ADD" :
                                    (insn.funct7 == 0b0100000) ? "SUB" : "ILLEGAL";
                    break;
                case 0b001: insn.mnemonic = "SLL";  break;
                case 0b010:
                    insn.mnemonic = (insn.funct7 == 0b0000000) ? "SLT" : "ILLEGAL";
                    break;
                case 0b011:
                    insn.mnemonic = (insn.funct7 == 0b0000000) ? "SLTU" : "ILLEGAL";
                    break;
                case 0b100:
                    insn.mnemonic = (insn.funct7 == 0b0000000) ? "XOR" : "ILLEGAL";
                    break;
                case 0b101:
                    insn.mnemonic = (insn.funct7 == 0b0000000) ? "SRL" :
                                    (insn.funct7 == 0b0100000) ? "SRA" : "ILLEGAL";
                    break;
                case 0b110:
                    insn.mnemonic = (insn.funct7 == 0b0000000) ? "OR" : "ILLEGAL";
                    break;
                case 0b111:
                    insn.mnemonic = (insn.funct7 == 0b0000000) ? "AND" : "ILLEGAL";
                    break;
                default: insn.is_valid = false;
            }

            // M-extension
            if (insn.funct7 == 0b0000001) {
                switch (insn.funct3) {
                    case 0b000: insn.mnemonic = "MUL";    break;
                    case 0b001: insn.mnemonic = "MULH";   break;
                    case 0b010: insn.mnemonic = "MULHSU"; break;
                    case 0b011: insn.mnemonic = "MULHU";  break;
                    case 0b100: insn.mnemonic = "DIV";    break;
                    case 0b101: insn.mnemonic = "DIVU";   break;
                    case 0b110: insn.mnemonic = "REM";    break;
                    case 0b111: insn.mnemonic = "REMU";   break;
                    default:    insn.is_valid = false;     break;
                }
            }
            break;
        }
        case OP_MISC_MEM: {
            insn.format = InsnFormat::I_TYPE;
            insn.immediate = 0;
            if (insn.funct3 == 0b000) {
                insn.mnemonic = "FENCE";
            } else {
                insn.is_valid = false;
            }
            break;
        }
        case OP_SYSTEM: {
            insn.format = InsnFormat::I_TYPE;
            if (insn.funct3 == 0b000) {
                uint64_t imm = bits(raw_bits, 31, 20);
                if (imm == 0b000000000000)      insn.mnemonic = "ECALL";
                else if (imm == 0b000000000001) insn.mnemonic = "EBREAK";
                else if (imm == 0b000100000010) insn.mnemonic = "WFI";
                else                            insn.mnemonic = "CUSTOM";
            } else if (insn.funct3 == 0b001) {
                insn.mnemonic = "CSRRW";
            } else if (insn.funct3 == 0b010) {
                insn.mnemonic = "CSRRS";
            } else if (insn.funct3 == 0b011) {
                insn.mnemonic = "CSRRC";
            } else if (insn.funct3 == 0b101) {
                insn.mnemonic = "CSRRWI";
            } else if (insn.funct3 == 0b110) {
                insn.mnemonic = "CSRRSI";
            } else if (insn.funct3 == 0b111) {
                insn.mnemonic = "CSRRCI";
            } else {
                insn.is_valid = false;
            }
            break;
        }
        case OP_OP_32: {
            insn.format = InsnFormat::R_TYPE;
            if (insn.funct7 == 0b0000000) {
                switch (insn.funct3) {
                    case 0b000: insn.mnemonic = "ADDW"; break;
                    case 0b001: insn.mnemonic = "SLLW"; break;
                    case 0b101:
                        insn.mnemonic = (bits(raw_bits, 31, 26) == 0b000000) ? "SRLW" : "SRAW";
                        break;
                    default: insn.is_valid = false;
                }
            } else if (insn.funct7 == 0b0100000 && insn.funct3 == 0b000) {
                insn.mnemonic = "SUBW";
            } else if (insn.funct7 == 0b0000001) {
                switch (insn.funct3) {
                    case 0b000: insn.mnemonic = "MULW";  break;
                    case 0b100: insn.mnemonic = "DIVW";  break;
                    case 0b101: insn.mnemonic = "DIVUW"; break;
                    case 0b110: insn.mnemonic = "REMW";  break;
                    case 0b111: insn.mnemonic = "REMUW"; break;
                    default:    insn.is_valid = false;    break;
                }
            } else {
                insn.is_valid = false;
            }
            break;
        }
        default:
            insn.is_valid = false;
            break;
    }

    return insn;
}

} // namespace triton
