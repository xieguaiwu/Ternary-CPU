#pragma once

#include <cstdint>
#include <string>
#include <memory>

namespace triton {

enum class InsnFormat : uint8_t { R_TYPE, I_TYPE, S_TYPE, B_TYPE, U_TYPE, J_TYPE, NONE };
enum class IsaType : uint8_t { RV32I, T20M, T27M };

struct DecodedInsn {
    uint32_t raw_bits = 0;        // Raw instruction bits (for RV32I: 32-bit; for ternary: packed bytes)
    uint64_t opcode = 0;
    uint64_t rd = 0;
    uint64_t rs1 = 0;
    uint64_t rs2 = 0;
    int64_t immediate = 0;       // Sign-extended immediate
    InsnFormat format = InsnFormat::NONE;
    IsaType isa = IsaType::RV32I;
    std::string mnemonic;
    uint64_t funct3 = 0;
    uint64_t funct7 = 0;
    uint8_t insn_bytes = 4;    // Instruction length in bytes
    bool is_valid = true;      // False for illegal instructions

    // Quick predicates
    bool is_branch() const {
        return format == InsnFormat::B_TYPE ||
               mnemonic == "JAL" || mnemonic == "JALR" ||
               mnemonic == "JMP";
    }
    bool is_load() const {
        return mnemonic == "LB" || mnemonic == "LH" || mnemonic == "LW" ||
               mnemonic == "LBU" || mnemonic == "LHU" ||
               mnemonic == "LD" || mnemonic == "LDB";
    }
    bool is_store() const {
        return mnemonic == "SB" || mnemonic == "SH" || mnemonic == "SW" ||
               mnemonic == "ST" || mnemonic == "STB";
    }
    bool is_alu() const {
        return !is_branch() && !is_load() && !is_store();
    }
};

// Base class for ISA decoders
class DecoderBase {
public:
    virtual ~DecoderBase() = default;
    virtual DecodedInsn decode(uint64_t raw_bits, uint64_t pc = 0) = 0;
    virtual IsaType isa_type() const = 0;
    virtual const char* name() const = 0;
    virtual uint8_t insn_length(uint64_t raw_bits) const { return 4; }
};

// Factory function
std::unique_ptr<DecoderBase> create_decoder(IsaType isa);

} // namespace triton
