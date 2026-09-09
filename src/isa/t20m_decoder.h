#pragma once

#include "insn.h"

namespace triton {

class T20MDecoder : public DecoderBase {
public:
    DecodedInsn decode(uint64_t raw_bits, uint64_t pc = 0) override;
    IsaType isa_type() const override { return IsaType::T20M; }
    const char* name() const override { return "T20M"; }
    uint8_t insn_length(uint64_t) const override { return 3; }  // 15 trits packed into 3 bytes

private:
    // Extract trit field from packed 3-byte instruction
    // Instruction word: raw_bits provides 3 bytes of packed data
    // We need to unpack the trit fields
    static uint64_t get_trits(uint64_t packed, int hi_trit, int lo_trit);
    static int64_t sign_extend_trit(uint64_t val, int trit_width);

    // Trit field positions for T20M:
    // R-type: opcode[5] | rs1[5] | rs2[3] | rd[2]  = 15 trits
    // I-type: opcode[5] | rs1[5] | imm[5]          = 15 trits
    // B-type: opcode[5] | rs1[5] | rs2[3] | offset[2] = 15 trits
    static constexpr int OPCODE_TRITS = 5;
    static constexpr int RS1_TRITS = 5;
    static constexpr int RS2_TRITS = 3;
    static constexpr int RD_TRITS = 2;
    static constexpr int IMM_TRITS = 5;
    static constexpr int OFFSET_TRITS = 2;
    static constexpr int TOTAL_TRITS = 15;
};

} // namespace triton
