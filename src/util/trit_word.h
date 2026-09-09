#pragma once

#include <cstdint>
#include <array>
#include <string>
#include <stdexcept>
#include <algorithm>

namespace triton {

// Trit encoding: 0 = -1 (⊖), 1 = 0, 2 = +1 (⊕)
// Internal: uint8_t per trit for simplicity

// Precomputed powers of 3
inline constexpr int64_t pow3(int exp) {
    int64_t r = 1;
    for (int i = 0; i < exp; ++i) r *= 3;
    return r;
}

template <size_t N>
class TritWord {
    static_assert(N > 0 && N <= 64, "TritWord supports 1-64 trits");

public:
    static constexpr size_t NUM_TRITS = N;
    static constexpr int64_t MAX_VALUE = (pow3(N) - 1) / 2;
    static constexpr int64_t MIN_VALUE = -MAX_VALUE;

    TritWord() { std::fill(trits_.begin(), trits_.end(), uint8_t(1)); }

    // Access trit at position i (0 = least significant)
    uint8_t raw(size_t i) const {
        if (i >= N) throw std::out_of_range("trit_word: index out of range");
        return trits_[i];
    }
    uint8_t& raw(size_t i) {
        if (i >= N) throw std::out_of_range("trit_word: index out of range");
        return trits_[i];
    }

    // Set/get balanced trit values {-1, 0, +1}
    void set(size_t i, int8_t val) {
        if (i >= N) throw std::out_of_range("trit_word: index out of range");
        if (val < -1 || val > 1) throw std::invalid_argument("trit must be -1, 0, or +1");
        trits_[i] = static_cast<uint8_t>(val + 1);
    }

    int8_t get(size_t i) const {
        if (i >= N) throw std::out_of_range("trit_word: index out of range");
        return static_cast<int8_t>(trits_[i]) - 1;
    }

    // Conversion to/from int64_t
    int64_t to_int64() const;
    void from_int64(int64_t val);

    // Arithmetic
    TritWord operator+(const TritWord& other) const;
    TritWord operator-(const TritWord& other) const;
    TritWord operator*(const TritWord& other) const;
    TritWord operator/(const TritWord& other) const;
    TritWord operator%(const TritWord& other) const;

    // Ternary logic: AND=min, OR=max, NOT=negate, NAND=-min, NOR=-max
    TritWord operator&(const TritWord& other) const;  // min
    TritWord operator|(const TritWord& other) const;  // max
    TritWord operator~() const;                       // negate
    TritWord operator^(const TritWord& other) const;  // ternary XOR

    TritWord operator-() const { return negate(); }

    // Shifts (multiply/divide by 3^k)
    TritWord sll(int shift) const;   // × 3^shift
    TritWord srl(int shift) const;   // ÷ 3^shift (round toward zero)
    TritWord rol(int shift) const;   // rotate left
    TritWord ror(int shift) const;   // rotate right

    // Comparison: -1, 0, +1
    int compare(const TritWord& other) const;

    TritWord abs() const;
    TritWord negate() const;
    int8_t sign() const;  // -1, 0, or +1

    std::string to_string() const;
    static TritWord from_string(const std::string& s);

    // Pack 5-trit group into a byte (for memory bridge)
    uint8_t pack_5trits(size_t start = 0) const;
    void unpack_5trits(uint8_t byte, size_t start = 0);

    bool operator==(const TritWord& other) const { return trits_ == other.trits_; }
    bool operator!=(const TritWord& other) const { return trits_ != other.trits_; }
    bool operator<(const TritWord& other) const { return compare(other) < 0; }
    bool operator>(const TritWord& other) const { return compare(other) > 0; }
    bool operator<=(const TritWord& other) const { return compare(other) <= 0; }
    bool operator>=(const TritWord& other) const { return compare(other) >= 0; }

    // Single-trit addition with carry: inputs 0/1/2 (-1/0/+1), returns {sum, carry_out}
    static std::pair<uint8_t, uint8_t> add_trits(uint8_t a, uint8_t b, uint8_t carry);
    static uint8_t mul_trits(uint8_t a, uint8_t b);

private:
    std::array<uint8_t, N> trits_{};
};

// --- Implementation (inline templates) ---

template <size_t N>
std::pair<uint8_t, uint8_t> TritWord<N>::add_trits(uint8_t a, uint8_t b, uint8_t carry) {
    // Unmap: 0→-1, 1→0, 2→+1
    int sa = static_cast<int>(a) - 1;
    int sb = static_cast<int>(b) - 1;
    int sc = static_cast<int>(carry) - 1;
    int sum = sa + sb + sc;

    // Wrap balanced ternary: sum ∈ [-3, 3] → {carry, digit} with digit ∈ {-1, 0, 1}
    int carry_out = 0;
    int digit = sum;

    if (digit > 1)  { carry_out = 1;  digit -= 3; }
    if (digit < -1) { carry_out = -1; digit += 3; }

    return {static_cast<uint8_t>(digit + 1), static_cast<uint8_t>(carry_out + 1)};
}

template <size_t N>
uint8_t TritWord<N>::mul_trits(uint8_t a, uint8_t b) {
    int sa = static_cast<int>(a) - 1;
    int sb = static_cast<int>(b) - 1;
    return static_cast<uint8_t>((sa * sb) + 1);
}

template <size_t N>
int64_t TritWord<N>::to_int64() const {
    int64_t result = 0;
    int64_t place = 1;
    for (size_t i = 0; i < N; ++i) {
        int8_t t = get(i);
        result += static_cast<int64_t>(t) * place;
        place *= 3;
    }
    return result;
}

template <size_t N>
void TritWord<N>::from_int64(int64_t val) {
    if (val > MAX_VALUE || val < MIN_VALUE)
        throw std::overflow_error("trit_word: value out of representable range");

    int64_t remaining = val;
    for (size_t i = 0; i < N; ++i) {
        int64_t mod = remaining % 3;
        // mod is in {-2, -1, 0, 1, 2} for negative numbers in C++
        // Adjust to balanced ternary digit {-1, 0, 1}
        if (mod > 1) mod -= 3;
        if (mod < -1) mod += 3;
        set(i, static_cast<int8_t>(mod));
        remaining = (remaining - mod) / 3;
    }
    if (remaining != 0)
        throw std::overflow_error("trit_word: truncation in from_int64");
}

template <size_t N>
TritWord<N> TritWord<N>::operator+(const TritWord& other) const {
    TritWord result;
    uint8_t carry = 1;  // 1 means 0 in our encoding (carry_in = 0)
    for (size_t i = 0; i < N; ++i) {
        auto [sum, carry_out] = add_trits(trits_[i], other.trits_[i], carry);
        result.trits_[i] = sum;
        carry = carry_out;
    }
    return result;
}

template <size_t N>
TritWord<N> TritWord<N>::operator-(const TritWord& other) const {
    return *this + (-other);
}

template <size_t N>
TritWord<N> TritWord<N>::operator*(const TritWord& other) const {
    // Balanced ternary multiplication via shift-and-add
    // For each multiplier trit at position i: partial product = multiplicand × trit × 3^i
    // Since trits are {-1, 0, +1}, each partial product is { -multiplicand, 0, +multiplicand } shifted left by i
    TritWord accum;
    for (size_t i = 0; i < N; ++i) {
        int8_t t = other.get(i);
        if (t == 0) continue;

        // Build partial product: multiplicand or -multiplicand, shifted left by i trits
        TritWord shifted;
        if (t == 1) {
            shifted = *this;
        } else {  // t == -1
            shifted = this->negate();
        }

        // Shift left by i trits (multiply by 3^i)
        // Move each trit from position j to position j+i
        // Must copy from HIGH to LOW to avoid overwriting source data
        for (size_t j = N; j > i; --j) {
            shifted.trits_[j - 1] = shifted.trits_[j - 1 - i];
        }
        for (size_t j = 0; j < i; ++j) {
            shifted.trits_[j] = 1;  // zero in lower positions
        }

        accum = accum + shifted;
    }
    return accum;
}

template <size_t N>
TritWord<N> TritWord<N>::operator/(const TritWord& other) const {
    // Restoring division for balanced ternary
    if (other.to_int64() == 0)
        throw std::domain_error("trit_word: division by zero");

    int64_t dividend = to_int64();
    int64_t divisor = other.to_int64();
    int64_t quotient = dividend / divisor;  // C++ truncates toward zero, matching our rounding
    TritWord result;
    result.from_int64(quotient);
    return result;
}

template <size_t N>
TritWord<N> TritWord<N>::operator%(const TritWord& other) const {
    if (other.to_int64() == 0)
        throw std::domain_error("trit_word: modulo by zero");
    int64_t remainder = to_int64() % other.to_int64();
    TritWord result;
    result.from_int64(remainder);
    return result;
}

template <size_t N>
TritWord<N> TritWord<N>::operator&(const TritWord& other) const {
    // Ternary AND = min(x, y): -1 < 0 < +1
    TritWord result;
    for (size_t i = 0; i < N; ++i) {
        int8_t a = get(i);
        int8_t b = other.get(i);
        result.set(i, std::min(a, b));
    }
    return result;
}

template <size_t N>
TritWord<N> TritWord<N>::operator|(const TritWord& other) const {
    // Ternary OR = max(x, y)
    TritWord result;
    for (size_t i = 0; i < N; ++i) {
        int8_t a = get(i);
        int8_t b = other.get(i);
        result.set(i, std::max(a, b));
    }
    return result;
}

template <size_t N>
TritWord<N> TritWord<N>::operator~() const {
    return negate();
}

template <size_t N>
TritWord<N> TritWord<N>::operator^(const TritWord& other) const {
    // Ternary XOR: sum modulo 3 in balanced representation
    // Map {-1,0,+1} → {0,1,2}, add mod 3, map back
    // Standard ternary logic: a ⊕ b = (enc(a) + enc(b)) mod 3, where enc(v) = v + 1
    TritWord result;
    for (size_t i = 0; i < N; ++i) {
        int8_t a = get(i), b = other.get(i);
        int ea = a + 1;   // map -1→0, 0→1, +1→2
        int eb = b + 1;
        int ex = (ea + eb) % 3;  // 0, 1, or 2
        int8_t r = static_cast<int8_t>(ex - 1);  // map back: 0→-1, 1→0, 2→+1
        result.set(i, r);
    }
    return result;
}

template <size_t N>
TritWord<N> TritWord<N>::sll(int shift) const {
    if (shift < 0) throw std::invalid_argument("negative shift not allowed in sll");
    if (shift >= static_cast<int>(N)) return TritWord();  // shift beyond width → zero
    TritWord result;
    for (size_t i = 0; i < N - static_cast<size_t>(shift); ++i)
        result.trits_[i + shift] = trits_[i];
    // lower trits are already 0 (value 1 in encoding)
    return result;
}

template <size_t N>
TritWord<N> TritWord<N>::srl(int shift) const {
    if (shift < 0) throw std::invalid_argument("negative shift not allowed in srl");
    if (shift >= static_cast<int>(N)) return TritWord();
    TritWord result;
    for (size_t i = 0; i < N - static_cast<size_t>(shift); ++i)
        result.trits_[i] = trits_[i + shift];
    return result;
}

template <size_t N>
TritWord<N> TritWord<N>::rol(int shift) const {
    shift = ((shift % static_cast<int>(N)) + static_cast<int>(N)) % static_cast<int>(N);
    TritWord result;
    for (size_t i = 0; i < N; ++i)
        result.trits_[(i + shift) % N] = trits_[i];
    return result;
}

template <size_t N>
TritWord<N> TritWord<N>::ror(int shift) const {
    shift = ((shift % static_cast<int>(N)) + static_cast<int>(N)) % static_cast<int>(N);
    return rol(N - shift);
}

template <size_t N>
int TritWord<N>::compare(const TritWord& other) const {
    for (size_t i = N; i > 0; --i) {
        int8_t a = get(i - 1), b = other.get(i - 1);
        if (a < b) return -1;
        if (a > b) return 1;
    }
    return 0;
}

template <size_t N>
TritWord<N> TritWord<N>::abs() const {
    int64_t v = to_int64();
    TritWord r;
    r.from_int64(v < 0 ? -v : v);
    return r;
}

template <size_t N>
TritWord<N> TritWord<N>::negate() const {
    TritWord result;
    for (size_t i = 0; i < N; ++i) {
        int8_t t = get(i);
        result.set(i, static_cast<int8_t>(-t));
    }
    return result;
}

template <size_t N>
int8_t TritWord<N>::sign() const {
    for (size_t i = N; i > 0; --i) {
        int8_t t = get(i - 1);
        if (t != 0) return t;
    }
    return 0;
}

template <size_t N>
std::string TritWord<N>::to_string() const {
    std::string s;
    bool printed = false;
    for (size_t i = N; i > 0; --i) {
        int8_t t = get(i - 1);
        if (!printed && t == 0) continue;
        printed = true;
        s += (t == -1) ? 'T' : (t == 0) ? '0' : '1';
    }
    if (!printed) s = "0";
    return s;
}

template <size_t N>
TritWord<N> TritWord<N>::from_string(const std::string& s) {
    TritWord result;
    size_t len = s.length();
    if (len > N) throw std::invalid_argument("string too long for trit word");
    for (size_t i = 0; i < len; ++i) {
        char c = s[len - 1 - i];
        int8_t v;
        if (c == 'T' || c == 't' || c == '-') v = -1;
        else if (c == '0') v = 0;
        else if (c == '1' || c == '+') v = 1;
        else throw std::invalid_argument("invalid trit character: " + std::string(1, c));
        result.set(i, v);
    }
    return result;
}

template <size_t N>
uint8_t TritWord<N>::pack_5trits(size_t start) const {
    // Map 5 trits (0/1/2 encoding) into a byte: value = sum trits[i]*3^i
    uint8_t byte = 0;
    uint8_t mult = 1;
    for (size_t i = 0; i < 5 && (start + i) < N; ++i) {
        byte += trits_[start + i] * mult;
        mult *= 3;
    }
    return byte;
}

template <size_t N>
void TritWord<N>::unpack_5trits(uint8_t byte, size_t start) {
    uint8_t remaining = byte;
    for (size_t i = 0; i < 5 && (start + i) < N; ++i) {
        trits_[start + i] = remaining % 3;
        remaining /= 3;
    }
}

} // namespace triton
