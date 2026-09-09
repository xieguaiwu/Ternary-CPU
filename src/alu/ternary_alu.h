#pragma once

#include "alu_base.h"
#include "util/trit_word.h"
#include <memory>
#include <array>
#include <unordered_map>

namespace triton {

// Ternary ALU implementing balanced ternary arithmetic for T20M/T27M
// Uses look-up tables for 5-trit sub-block operations for performance
// All operations work on trit-packed 64-bit values (internal representation)

class TernaryALU : public AluBase {
public:
    explicit TernaryALU(uint8_t num_trits = 20);

    AluOutput execute(const AluInput& input) override;
    const char* name() const override { return "TernaryALU"; }
    uint64_t estimated_gate_count() const override;

    // Number of trits this ALU operates on
    uint8_t num_trits() const { return num_trits_; }

    // Precompute lookup tables (call once at startup)
    static void init_tables();

private:
    uint8_t num_trits_;

    // --- Internal operations on unpacked trit arrays ---
    using TritArray = std::array<uint8_t, 32>;  // max 27 trits + padding

    void unpack(uint64_t packed, TritArray& arr, size_t& n_trits) const;
    uint64_t pack(const TritArray& arr, size_t n_trits) const;

    // Arithmetic
    void add_ternary(const TritArray& a, const TritArray& b, TritArray& result, bool& overflow) const;
    void sub_ternary(const TritArray& a, const TritArray& b, TritArray& result, bool& overflow) const;
    void mul_ternary(const TritArray& a, const TritArray& b, TritArray& result, bool& overflow) const;
    void div_ternary(const TritArray& a, const TritArray& b, TritArray& result, bool& overflow) const;

    // Logical (ternary: AND=min, OR=max, NOT=negate, NAND=-min, NOR=-max)
    void and_ternary(const TritArray& a, const TritArray& b, TritArray& result) const;
    void or_ternary(const TritArray& a, const TritArray& b, TritArray& result) const;
    void xor_ternary(const TritArray& a, const TritArray& b, TritArray& result) const;
    void not_ternary(const TritArray& a, TritArray& result) const;
    void nand_ternary(const TritArray& a, const TritArray& b, TritArray& result) const;
    void nor_ternary(const TritArray& a, const TritArray& b, TritArray& result) const;

    // Shifts
    void sll_ternary(const TritArray& a, int shift, TritArray& result) const;
    void srl_ternary(const TritArray& a, int shift, TritArray& result) const;
    void sra_ternary(const TritArray& a, int shift, TritArray& result) const;
    void rol_ternary(const TritArray& a, int shift, TritArray& result) const;
    void ror_ternary(const TritArray& a, int shift, TritArray& result) const;

    // Comparison
    int compare_ternary(const TritArray& a, const TritArray& b) const;

    // Utility
    void abs_ternary(const TritArray& a, TritArray& result) const;
    void negate_ternary(const TritArray& a, TritArray& result) const;
    int8_t sign_ternary(const TritArray& a) const;
    void inc_ternary(TritArray& a) const;
    void dec_ternary(TritArray& a) const;

    // --- Look-up tables for 5-trit sub-block operations ---
    // add_lut[243][243] = {sum, carry_out}
    struct Add5Result { uint8_t sum; uint8_t carry_out; };
    static std::array<std::array<Add5Result, 243>, 243> add5_lut_;
    // mul_lut[243][243] = product
    static std::array<std::array<uint8_t, 243>, 243> mul5_lut_;
    static bool tables_initialized_;

    void add_5trits(uint8_t a_encoded, uint8_t b_encoded, uint8_t& sum, uint8_t& carry_out) const;
    void mul_5trits(uint8_t a_encoded, uint8_t b_encoded, uint8_t& product) const;
};

} // namespace triton
