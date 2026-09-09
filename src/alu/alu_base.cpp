#include "alu_base.h"
#include "ternary_alu.h"

namespace triton {

std::unique_ptr<AluBase> AluBase::create(bool ternary_mode, uint8_t trits_per_reg) {
    if (ternary_mode) {
        return std::make_unique<TernaryALU>(trits_per_reg);
    }
    // For binary mode, create a TernaryALU with width 0 (falls back to binary ops)
    // The TernaryALU now supports arbitrary widths
    return std::make_unique<TernaryALU>(0);
}

} // namespace triton
