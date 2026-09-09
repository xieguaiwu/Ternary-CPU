#pragma once

#include "insn.h"

namespace triton {

class RV32IDecoder : public DecoderBase {
public:
    DecodedInsn decode(uint64_t raw_bits, uint64_t pc = 0) override;
    IsaType isa_type() const override { return IsaType::RV32I; }
    const char* name() const override { return "RV32I"; }
    uint8_t insn_length(uint64_t) const override { return 4; }

private:
    // Decode helpers
    static uint64_t bit(uint64_t v, int pos) { return (v >> pos) & 1; }
    static uint64_t bits(uint64_t v, int hi, int lo) {
        return (v >> lo) & ((1ull << (hi - lo + 1)) - 1);
    }
    static int64_t sign_extend(uint64_t v, int bit_width) {
        uint64_t sign = (v >> (bit_width - 1)) & 1;
        if (sign) v |= (~0ull) << bit_width;
        return static_cast<int64_t>(v);
    }

    static constexpr uint64_t OP_LUI     = 0b0110111;
    static constexpr uint64_t OP_AUIPC   = 0b0010111;
    static constexpr uint64_t OP_JAL     = 0b1101111;
    static constexpr uint64_t OP_JALR    = 0b1100111;
    static constexpr uint64_t OP_BRANCH  = 0b1100011;
    static constexpr uint64_t OP_LOAD    = 0b0000011;
    static constexpr uint64_t OP_STORE   = 0b0100011;
    static constexpr uint64_t OP_OP_IMM  = 0b0010011;
    static constexpr uint64_t OP_OP      = 0b0110011;
    static constexpr uint64_t OP_OP_32   = 0b0111011;
    static constexpr uint64_t OP_MISC_MEM= 0b0001111;
    static constexpr uint64_t OP_SYSTEM  = 0b1110011;
    static constexpr uint64_t OP_AMO     = 0b0101111;
};

} // namespace triton
