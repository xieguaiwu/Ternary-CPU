#include "ternary_alu.h"
#include <cstring>

namespace triton {

// Static members
std::array<std::array<TernaryALU::Add5Result, 243>, 243> TernaryALU::add5_lut_;
std::array<std::array<uint8_t, 243>, 243> TernaryALU::mul5_lut_;
bool TernaryALU::tables_initialized_ = false;

TernaryALU::TernaryALU(uint8_t num_trits)
    : num_trits_(num_trits) {
    // Accept any width 1-32; supported modes (20, 27) get 5-trit LUT optimization
    if (num_trits > 32)
        throw std::invalid_argument("TernaryALU: max 32 trits");
    if (!tables_initialized_) init_tables();
}

void TernaryALU::init_tables() {
    if (tables_initialized_) return;

    // Precomputed powers of 3: pow3[i] = 3^i
    const int pow3[10] = {1, 3, 9, 27, 81, 243, 729, 2187, 6561, 19683};

    // Precompute 5-trit addition table
    // Each 5-trit group is encoded as: value = sum(trit_i * 3^i), where trit_i ∈ {0, 1, 2}
    for (int a = 0; a < 243; ++a) {
        for (int b = 0; b < 243; ++b) {
            // Decode to individual trits
            int carry = 0;  // carry = 0 initially
            int result = 0;
            int mult = 1;
            int carry_out = 0;

            for (int pos = 0; pos < 5; ++pos) {
                int ta = (a / pow3[pos]) % 3;  // a's trit at pos, using precomputed pow3
                int tb = (b / pow3[pos]) % 3;

                // Map 0/1/2 → -1/0/+1
                int sa = ta - 1;
                int sb = tb - 1;
                int sc = carry;  // already -1/0/+1

                int sum = sa + sb + sc;
                int digit = sum;
                carry = 0;
                if (digit > 1)  { carry = 1;  digit -= 3; }
                if (digit < -1) { carry = -1; digit += 3; }

                // Map back to 0/1/2 encoding
                result += (digit + 1) * mult;
                mult *= 3;
            }

            // Carry after 5 trits (carry_out is -1, 0, or +1, encoded as 0, 1, 2)
            carry_out = carry + 1;

            add5_lut_[a][b] = {static_cast<uint8_t>(result), static_cast<uint8_t>(carry_out)};
        }
    }

    // Precompute 5-trit multiplication table
    for (int a = 0; a < 243; ++a) {
        for (int b = 0; b < 243; ++b) {
            int product = 0;
            int mult = 1;

            for (int pos_a = 0; pos_a < 5; ++pos_a) {
                int ta = (a / pow3[pos_a]) % 3;
                int sa = ta - 1;
                if (sa == 0) continue;

                // Shifted multiplicand = b * 3^pos_a
                int shifted = 0;
                int inner_mult = 1;

                // Multiply b by 3^pos_a (shift left by pos_a trits)
                int shift = pos_a;
                for (int pos_b = 0; pos_b < 5; ++pos_b) {
                    int tb = (b / pow3[pos_b]) % 3;
                    int sb = tb - 1;
                    int sp = sa * sb;  // product trit: -1, 0, or +1
                    if (sp != 0) {
                        int pos = pos_b + shift;
                        if (pos < 10) {  // 5+5 max = 10 trits
                            shifted += (sp + 1) * pow3[pos];
                        }
                    }
                }
                product += shifted;
            }

            // Normalize product to balanced ternary encoding
            // For 10-trit result, take lower 5 trits for mul5_lut
            // Upper trits (carry/overflow) handled at word level
            int final_val = 0;
            int remaining = product;
            for (int pos = 0; pos < 5; ++pos) {
                int mod = remaining % 3;
                if (mod > 1) mod -= 3;
                if (mod < -1) mod += 3;
                final_val += (mod + 1) * pow3[pos];
                remaining = (remaining - mod) / 3;
            }

            mul5_lut_[a][b] = static_cast<uint8_t>(final_val);
        }
    }

    tables_initialized_ = true;
}

void TernaryALU::unpack(uint64_t packed, TritArray& arr, size_t& n_trits) const {
    // Unpack trits from a 64-bit packed format
    // Encoding: each trit is stored in 2 bits (values 0, 1, 2)
    // So 32 trits max in 64 bits
    n_trits = (num_trits_ <= 27) ? num_trits_ : 27;
    for (size_t i = 0; i < n_trits; ++i) {
        arr[i] = (packed >> (2 * i)) & 0x3;
    }
}

uint64_t TernaryALU::pack(const TritArray& arr, size_t n_trits) const {
    uint64_t result = 0;
    for (size_t i = 0; i < n_trits; ++i) {
        result |= (static_cast<uint64_t>(arr[i] & 0x3)) << (2 * i);
    }
    return result;
}

void TernaryALU::add_ternary(const TritArray& a, const TritArray& b,
                              TritArray& result, bool& overflow) const {
    uint8_t carry = 1;  // 1 means carry=0 in our encoding
    for (size_t i = 0; i < num_trits_; ++i) {
        // Use 5-trit LUT if possible, otherwise single trit
        if (i + 5 <= num_trits_ && carry == 1) {  // no carry in from previous
            // Pack 5 trits from a and b
            uint8_t a5 = 0, b5 = 0, mult = 1;
            for (size_t j = 0; j < 5; ++j) {
                a5 += a[i + j] * mult;
                b5 += b[i + j] * mult;
                mult *= 3;
            }
            auto [sum5, carry5] = add5_lut_[a5][b5];
            // Unpack result with integer arithmetic (no floating-point)
            int tmp = sum5;
            for (size_t j = 0; j < 5; ++j) {
                result[i + j] = tmp % 3;
                tmp /= 3;
            }
            carry = carry5;
            i += 4;  // loop will also increment by 1, total +5
        } else {
            auto [sum, carry_out] = TritWord<1>::add_trits(a[i], b[i], carry);
            result[i] = sum;
            carry = carry_out;
        }
    }
    // Overflow: carry out from the most significant trit
    overflow = (carry != 1);  // carry != 0
}

void TernaryALU::sub_ternary(const TritArray& a, const TritArray& b,
                              TritArray& result, bool& overflow) const {
    // Negate b then add
    TritArray neg_b;
    for (size_t i = 0; i < num_trits_; ++i) {
        int8_t t = static_cast<int8_t>(b[i]) - 1;
        neg_b[i] = static_cast<uint8_t>((-t) + 1);
    }
    add_ternary(a, neg_b, result, overflow);
}

void TernaryALU::mul_ternary(const TritArray& a, const TritArray& b,
                              TritArray& result, bool& overflow) const {
    // Initialize result to zero
    std::fill(result.begin(), result.end(), uint8_t(1));

    // For each trit in multiplier b
    for (size_t i = 0; i < num_trits_; ++i) {
        int8_t tb = static_cast<int8_t>(b[i]) - 1;
        if (tb == 0) continue;

        // Build shifted partial product
        TritArray partial;
        std::fill(partial.begin(), partial.end(), uint8_t(1));

        if (tb == 1) {
            for (size_t j = 0; j < num_trits_ - i; ++j)
                partial[j + i] = a[j];
        } else {  // tb == -1
            for (size_t j = 0; j < num_trits_ - i; ++j) {
                int8_t ta = static_cast<int8_t>(a[j]) - 1;
                partial[j + i] = static_cast<uint8_t>((-ta) + 1);
            }
        }

        // Add partial product to result
        TritArray temp;
        bool ovf;
        add_ternary(result, partial, temp, ovf);
        result = temp;
    }
    overflow = false;  // Multi-word multiplication would track this
}

void TernaryALU::div_ternary(const TritArray& a, const TritArray& b,
                              TritArray& result, bool& overflow) const {
    // Convert to int64, divide, convert back
    // This is correct for balanced ternary with round-toward-zero
    int64_t val_a = 0, val_b = 0, mult = 1;
    for (size_t i = 0; i < num_trits_; ++i) {
        val_a += (static_cast<int64_t>(a[i]) - 1) * mult;
        val_b += (static_cast<int64_t>(b[i]) - 1) * mult;
        mult *= 3;
    }

    if (val_b == 0) {
        overflow = true;
        std::fill(result.begin(), result.end(), uint8_t(1));
        return;
    }

    int64_t quotient = val_a / val_b;  // C++ truncates toward zero
    overflow = (quotient > TritWord<27>::MAX_VALUE || quotient < TritWord<27>::MIN_VALUE);

    int64_t remaining = quotient;
    for (size_t i = 0; i < num_trits_; ++i) {
        int64_t mod = remaining % 3;
        if (mod > 1) mod -= 3;
        if (mod < -1) mod += 3;
        result[i] = static_cast<uint8_t>(mod + 1);
        remaining = (remaining - mod) / 3;
    }
}

void TernaryALU::and_ternary(const TritArray& a, const TritArray& b, TritArray& result) const {
    for (size_t i = 0; i < num_trits_; ++i) {
        int8_t va = static_cast<int8_t>(a[i]) - 1;
        int8_t vb = static_cast<int8_t>(b[i]) - 1;
        result[i] = static_cast<uint8_t>(std::min(va, vb) + 1);
    }
}

void TernaryALU::or_ternary(const TritArray& a, const TritArray& b, TritArray& result) const {
    for (size_t i = 0; i < num_trits_; ++i) {
        int8_t va = static_cast<int8_t>(a[i]) - 1;
        int8_t vb = static_cast<int8_t>(b[i]) - 1;
        result[i] = static_cast<uint8_t>(std::max(va, vb) + 1);
    }
}

void TernaryALU::xor_ternary(const TritArray& a, const TritArray& b, TritArray& result) const {
    for (size_t i = 0; i < num_trits_; ++i) {
        int8_t va = static_cast<int8_t>(a[i]) - 1;
        int8_t vb = static_cast<int8_t>(b[i]) - 1;
        // Map {-1,0,+1} → {0,1,2}, add mod 3, map back
        int ea = va + 1;
        int eb = vb + 1;
        int ex = (ea + eb) % 3;
        int8_t r = static_cast<int8_t>(ex - 1);
        result[i] = static_cast<uint8_t>(r + 1);
    }
}

void TernaryALU::not_ternary(const TritArray& a, TritArray& result) const {
    for (size_t i = 0; i < num_trits_; ++i) {
        int8_t va = static_cast<int8_t>(a[i]) - 1;
        result[i] = static_cast<uint8_t>((-va) + 1);
    }
}

void TernaryALU::nand_ternary(const TritArray& a, const TritArray& b, TritArray& result) const {
    and_ternary(a, b, result);
    // Negate: flip each trit
    for (size_t i = 0; i < num_trits_; ++i) {
        int8_t v = static_cast<int8_t>(result[i]) - 1;
        result[i] = static_cast<uint8_t>((-v) + 1);
    }
}

void TernaryALU::nor_ternary(const TritArray& a, const TritArray& b, TritArray& result) const {
    or_ternary(a, b, result);
    for (size_t i = 0; i < num_trits_; ++i) {
        int8_t v = static_cast<int8_t>(result[i]) - 1;
        result[i] = static_cast<uint8_t>((-v) + 1);
    }
}

void TernaryALU::sll_ternary(const TritArray& a, int shift, TritArray& result) const {
    std::fill(result.begin(), result.end(), uint8_t(1));  // zero
    if (shift >= static_cast<int>(num_trits_)) return;
    for (size_t i = 0; i < num_trits_ - static_cast<size_t>(shift); ++i)
        result[i + shift] = a[i];
}

void TernaryALU::srl_ternary(const TritArray& a, int shift, TritArray& result) const {
    std::fill(result.begin(), result.end(), uint8_t(1));
    if (shift >= static_cast<int>(num_trits_)) return;
    for (size_t i = 0; i < num_trits_ - static_cast<size_t>(shift); ++i)
        result[i] = a[i + shift];
}

void TernaryALU::sra_ternary(const TritArray& a, int shift, TritArray& result) const {
    int8_t sign_bit = static_cast<int8_t>(a[num_trits_ - 1]) - 1;  // sign trit
    result.fill(static_cast<uint8_t>(sign_bit + 1));
    if (shift >= static_cast<int>(num_trits_)) return;
    for (size_t i = 0; i < num_trits_ - static_cast<size_t>(shift); ++i)
        result[i] = a[i + shift];
}

void TernaryALU::rol_ternary(const TritArray& a, int shift, TritArray& result) const {
    shift = ((shift % static_cast<int>(num_trits_)) + static_cast<int>(num_trits_)) % static_cast<int>(num_trits_);
    for (size_t i = 0; i < num_trits_; ++i)
        result[(i + shift) % num_trits_] = a[i];
}

void TernaryALU::ror_ternary(const TritArray& a, int shift, TritArray& result) const {
    shift = ((shift % static_cast<int>(num_trits_)) + static_cast<int>(num_trits_)) % static_cast<int>(num_trits_);
    rol_ternary(a, num_trits_ - shift, result);
}

int TernaryALU::compare_ternary(const TritArray& a, const TritArray& b) const {
    for (size_t i = num_trits_; i > 0; --i) {
        int8_t va = static_cast<int8_t>(a[i - 1]) - 1;
        int8_t vb = static_cast<int8_t>(b[i - 1]) - 1;
        if (va < vb) return -1;
        if (va > vb) return 1;
    }
    return 0;
}

void TernaryALU::abs_ternary(const TritArray& a, TritArray& result) const {
    int8_t s = sign_ternary(a);
    if (s < 0) {
        for (size_t i = 0; i < num_trits_; ++i) {
            int8_t v = static_cast<int8_t>(a[i]) - 1;
            result[i] = static_cast<uint8_t>((-v) + 1);
        }
    } else {
        memcpy(&result[0], &a[0], num_trits_);
    }
}

void TernaryALU::negate_ternary(const TritArray& a, TritArray& result) const {
    for (size_t i = 0; i < num_trits_; ++i) {
        int8_t v = static_cast<int8_t>(a[i]) - 1;
        result[i] = static_cast<uint8_t>((-v) + 1);
    }
}

int8_t TernaryALU::sign_ternary(const TritArray& a) const {
    for (size_t i = num_trits_; i > 0; --i) {
        int8_t v = static_cast<int8_t>(a[i - 1]) - 1;
        if (v != 0) return v;
    }
    return 0;
}

void TernaryALU::inc_ternary(TritArray& a) const {
    // Add 1 (which is encoded as trit value 2)
    uint8_t carry = 2;  // carry = +1
    for (size_t i = 0; i < num_trits_; ++i) {
        auto [sum, carry_out] = TritWord<1>::add_trits(a[i], uint8_t(1), carry);
        a[i] = sum;
        carry = carry_out;
        if (carry == 1) break;  // no more carry
    }
}

void TernaryALU::dec_ternary(TritArray& a) const {
    // Add -1 (which is encoded as trit value 0)
    uint8_t carry = 0;  // carry = -1
    for (size_t i = 0; i < num_trits_; ++i) {
        auto [sum, carry_out] = TritWord<1>::add_trits(a[i], uint8_t(1), carry);
        a[i] = sum;
        carry = carry_out;
        if (carry == 1) break;
    }
}

AluOutput TernaryALU::execute(const AluInput& input) {
    AluOutput output{};
    output.zero = false;
    output.sign = 0;

    if (!input.is_ternary_mode) {
        // Fallback: direct binary ops for register values
        // Used for RV32I and address arithmetic in ternary mode
        // All values are 32-bit (masked to 0xFFFFFFFF) for RV32I compatibility
        const uint64_t MASK32 = 0xFFFFFFFFULL;
        uint64_t op2 = input.use_immediate ? static_cast<uint64_t>(input.immediate) : input.rs2_val;
        switch (input.op) {
            case AluOp::ADD:
                output.result = (input.rs1_val + op2) & MASK32;
                break;
            case AluOp::SUB:
                output.result = (input.rs1_val - op2) & MASK32;
                break;
            case AluOp::MUL:
                output.result = (input.rs1_val * op2) & MASK32;
                break;
            case AluOp::DIV: {
                int32_t a = static_cast<int32_t>(input.rs1_val);
                int32_t b = static_cast<int32_t>(op2);
                output.result = (b != 0) ? (static_cast<uint32_t>(a / b) & MASK32) : 0;
                break;
            }
            case AluOp::AND_:
                output.result = input.rs1_val & op2;
                break;
            case AluOp::OR_:
                output.result = input.rs1_val | op2;
                break;
            case AluOp::XOR_:
                output.result = input.rs1_val ^ op2;
                break;
            case AluOp::SLL:
                output.result = (input.rs1_val << (op2 & 0x1F)) & MASK32;
                break;
            case AluOp::SRL:
                output.result = (input.rs1_val >> (op2 & 0x1F)) & MASK32;
                break;
            case AluOp::SRA: {
                int32_t a = static_cast<int32_t>(input.rs1_val);
                output.result = static_cast<uint32_t>(a >> (op2 & 0x1F)) & MASK32;
                break;
            }
            case AluOp::SLT: {
                int32_t a = static_cast<int32_t>(input.rs1_val);
                int32_t b = static_cast<int32_t>(op2);
                output.result = (a < b) ? 1 : 0;
                break;
            }
            case AluOp::SLTU:
                output.result = (input.rs1_val < op2) ? 1 : 0;
                break;
            case AluOp::MOV:
                output.result = input.use_immediate ? static_cast<uint64_t>(input.immediate) : input.rs1_val;
                break;
            case AluOp::NOT_:
                output.result = (~input.rs1_val) & MASK32;
                break;
            case AluOp::CMPEQ:
                output.result = (input.rs1_val == op2) ? 1 : 0;
                break;
            case AluOp::CMPLT:
                output.result = (static_cast<int32_t>(input.rs1_val) < static_cast<int32_t>(op2)) ? 1 : 0;
                break;
            case AluOp::INC:
                output.result = (input.rs1_val + 1) & MASK32;
                break;
            case AluOp::DEC:
                output.result = (input.rs1_val - 1) & MASK32;
                break;
            case AluOp::NOP:
                output.result = 0;
                break;
            default:
                output.result = 0;
                break;
        }
        output.zero = (output.result == 0);
        output.sign = (static_cast<int32_t>(output.result) < 0) ? -1 : (output.result != 0 ? 1 : 0);
        return output;
    }

    // Ternary mode operations
    TritArray a_arr, b_arr, result_arr;
    size_t n_trits_a, n_trits_b;
    unpack(input.rs1_val, a_arr, n_trits_a);
    unpack(input.use_immediate ? 0 : input.rs2_val, b_arr, n_trits_b);
    std::fill(result_arr.begin(), result_arr.end(), uint8_t(1));

    switch (input.op) {
        case AluOp::ADD: {
            bool ovf = false;
            add_ternary(a_arr, b_arr, result_arr, ovf);
            output.overflow = ovf;
            break;
        }
        case AluOp::SUB: {
            bool ovf = false;
            sub_ternary(a_arr, b_arr, result_arr, ovf);
            output.overflow = ovf;
            break;
        }
        case AluOp::MUL: {
            bool ovf = false;
            mul_ternary(a_arr, b_arr, result_arr, ovf);
            output.overflow = ovf;
            break;
        }
        case AluOp::DIV: {
            bool ovf = false;
            div_ternary(a_arr, b_arr, result_arr, ovf);
            output.overflow = ovf;
            break;
        }
        case AluOp::MOD: {
            // a % b = a - (a/b)*b
            bool ovf1 = false, ovf2 = false;
            TritArray quot, prod;
            div_ternary(a_arr, b_arr, quot, ovf1);
            mul_ternary(quot, b_arr, prod, ovf2);
            sub_ternary(a_arr, prod, result_arr, ovf1);
            output.overflow = ovf1 || ovf2;
            break;
        }
        case AluOp::ABS:
            abs_ternary(a_arr, result_arr);
            break;
        case AluOp::NEG:
            negate_ternary(a_arr, result_arr);
            break;
        case AluOp::SIGN:
            output.sign = sign_ternary(a_arr);
            result_arr[0] = static_cast<uint8_t>(output.sign + 1);
            break;
        case AluOp::INC:
            result_arr = a_arr;
            inc_ternary(result_arr);
            break;
        case AluOp::DEC:
            result_arr = a_arr;
            dec_ternary(result_arr);
            break;
        case AluOp::AND_:
            and_ternary(a_arr, b_arr, result_arr);
            break;
        case AluOp::OR_:
            or_ternary(a_arr, b_arr, result_arr);
            break;
        case AluOp::XOR_:
            xor_ternary(a_arr, b_arr, result_arr);
            break;
        case AluOp::NOT_:
            not_ternary(a_arr, result_arr);
            break;
        case AluOp::NAND_:
            nand_ternary(a_arr, b_arr, result_arr);
            break;
        case AluOp::NOR_:
            nor_ternary(a_arr, b_arr, result_arr);
            break;
        case AluOp::SLL:
            sll_ternary(a_arr, static_cast<int>(input.use_immediate ? input.immediate : (static_cast<int8_t>(b_arr[0]) - 1)), result_arr);
            break;
        case AluOp::SRL:
            srl_ternary(a_arr, static_cast<int>(input.use_immediate ? input.immediate : (static_cast<int8_t>(b_arr[0]) - 1)), result_arr);
            break;
        case AluOp::SRA:
            sra_ternary(a_arr, static_cast<int>(input.use_immediate ? input.immediate : (static_cast<int8_t>(b_arr[0]) - 1)), result_arr);
            break;
        case AluOp::ROTL:
            rol_ternary(a_arr, static_cast<int>(input.use_immediate ? input.immediate : (static_cast<int8_t>(b_arr[0]) - 1)), result_arr);
            break;
        case AluOp::ROTR:
            ror_ternary(a_arr, static_cast<int>(input.use_immediate ? input.immediate : (static_cast<int8_t>(b_arr[0]) - 1)), result_arr);
            break;
        case AluOp::CMPEQ: {
            int cmp = compare_ternary(a_arr, b_arr);
            result_arr[0] = (cmp == 0) ? static_cast<uint8_t>(2) : static_cast<uint8_t>(1);  // +1 for true, 0 for false
            output.sign = static_cast<int8_t>((cmp == 0) ? 1 : 0);
            break;
        }
        case AluOp::CMPLT: {
            int cmp = compare_ternary(a_arr, b_arr);
            result_arr[0] = (cmp < 0) ? static_cast<uint8_t>(2) : static_cast<uint8_t>(1);
            output.sign = static_cast<int8_t>((cmp < 0) ? 1 : 0);
            break;
        }
        case AluOp::CMPLE: {
            int cmp = compare_ternary(a_arr, b_arr);
            result_arr[0] = (cmp <= 0) ? static_cast<uint8_t>(2) : static_cast<uint8_t>(1);
            output.sign = static_cast<int8_t>((cmp <= 0) ? 1 : 0);
            break;
        }
        case AluOp::CMPNE: {
            int cmp = compare_ternary(a_arr, b_arr);
            result_arr[0] = (cmp != 0) ? static_cast<uint8_t>(2) : static_cast<uint8_t>(1);
            output.sign = static_cast<int8_t>((cmp != 0) ? 1 : 0);
            break;
        }
        case AluOp::CMPGE: {
            int cmp = compare_ternary(a_arr, b_arr);
            result_arr[0] = (cmp >= 0) ? static_cast<uint8_t>(2) : static_cast<uint8_t>(1);
            break;
        }
        case AluOp::CMPGT: {
            int cmp = compare_ternary(a_arr, b_arr);
            result_arr[0] = (cmp > 0) ? static_cast<uint8_t>(2) : static_cast<uint8_t>(1);
            break;
        }
        case AluOp::MOV:
            result_arr = input.use_immediate ? b_arr : a_arr;
            break;
        case AluOp::SWAP:
            // SWAP: swap rs1 and rs2 — unusual, handled at pipeline level
            result_arr = b_arr;
            break;
        case AluOp::NOP:
        case AluOp::HALT:
        case AluOp::TRAP:
        case AluOp::RTI:
        default:
            break;
    }

    output.result = pack(result_arr, num_trits_);
    output.zero = (compare_ternary(result_arr, TritArray{}) == 0);
    output.sign = sign_ternary(result_arr);

    return output;
}

uint64_t TernaryALU::estimated_gate_count() const {
    // Rough estimate based on transistor counts
    // Each trit ALU function is ~1.5-2× a binary equivalent
    // Base: ~1000 gates for simple 32-bit ALU; ternary ~1500-2000 for 20-trit
    if (num_trits_ == 20) return 1800;
    if (num_trits_ == 27) return 2500;
    return 1000;
}

} // namespace triton
