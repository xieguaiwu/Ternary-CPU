#pragma once
#include "insn.h"
#include <memory>

namespace triton {

// ══════════════════════════════════════════════════════════════════════
//  Decoder factory — creates the correct decoder for an ISA variant.
//
//  Usage:
//    auto dec = create_decoder(IsaType::T20M);
//    DecodedInsn insn = dec->decode(raw_bytes);
// ══════════════════════════════════════════════════════════════════════

std::unique_ptr<DecoderBase> create_decoder(IsaType isa);

// Convenience: return the native instruction length in bytes for an ISA.
constexpr uint8_t insn_bytes_for(IsaType isa) noexcept {
    switch (isa) {
    case IsaType::RV32I: return 4;
    case IsaType::T20M:  return 3;
    case IsaType::T27M:  return 4;
    }
    return 4;  // unreachable
}

// Convenience: return a string label for the ISA.
constexpr const char* isa_name(IsaType isa) noexcept {
    switch (isa) {
    case IsaType::RV32I: return "rv32i";
    case IsaType::T20M:  return "t20m";
    case IsaType::T27M:  return "t27m";
    }
    return "unknown";
}

} // namespace triton
