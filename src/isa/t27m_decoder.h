#pragma once

#include "insn.h"

namespace triton {

class T27MDecoder : public DecoderBase {
public:
    DecodedInsn decode(uint64_t raw_bits, uint64_t pc = 0) override;
    IsaType isa_type() const override { return IsaType::T27M; }
    const char* name() const override { return "T27M"; }
    uint8_t insn_length(uint64_t) const override { return 4; }

private:
    static uint64_t get_trits(uint64_t packed, int hi_trit, int lo_trit);
    static int64_t sign_extend_trit(uint64_t val, int trit_width);

    static constexpr int OPCODE_TRITS = 5;
    static constexpr int RS1_TRITS = 5;
    static constexpr int RS2_TRITS = 4;
    static constexpr int RD_TRITS = 4;
    static constexpr int IMM_TRITS = 8;
    static constexpr int OFFSET_TRITS = 4;
    static constexpr int TOTAL_TRITS = 18;
};

} // namespace triton
