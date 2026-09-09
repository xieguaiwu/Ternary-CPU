#include "insn.h"
#include "rv32i_decoder.h"
#include "t20m_decoder.h"
#include "t27m_decoder.h"
#include <stdexcept>

namespace triton {

std::unique_ptr<DecoderBase> create_decoder(IsaType isa) {
    switch (isa) {
        case IsaType::RV32I: return std::make_unique<RV32IDecoder>();
        case IsaType::T20M:  return std::make_unique<T20MDecoder>();
        case IsaType::T27M:  return std::make_unique<T27MDecoder>();
        default:
            throw std::invalid_argument("Unknown ISA type");
    }
}

} // namespace triton
