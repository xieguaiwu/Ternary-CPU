#pragma once

#include <cstdint>
#include <array>
#include <cstddef>

namespace triton {

// 5-trit ↔ 1 byte encoding bridge
// Each 5-trit group (3^5 = 243 states) is packed into 1 byte (< 256)
class TernaryBridge {
public:
    static constexpr size_t TRITS_PER_BYTE = 5;
    static constexpr size_t BYTE_ENCODINGS = 256;
    static constexpr size_t TRIT_ENCODINGS = 243; // 3^5

    // Pack 5 trits {0,1,2} into 1 byte
    // byte = sum_{i=0}^{4} trits[i] * 3^i
    static uint8_t pack_5trits(const uint8_t* trits);

    // Unpack 1 byte into 5 trits
    static void unpack_5trits(uint8_t byte, uint8_t* out_trits);

    // Pack a full word of N trits into bytes
    template <size_t N>
    static void pack_word(const uint8_t* trits, uint8_t* bytes, size_t& num_bytes) {
        num_bytes = (N + 4) / 5;
        for (size_t g = 0; g < num_bytes; ++g) {
            size_t start = g * 5;
            bytes[g] = pack_5trits(trits + start);
        }
    }

    // Unpack bytes into N trits
    template <size_t N>
    static void unpack_word(const uint8_t* bytes, size_t num_bytes, uint8_t* out_trits) {
        for (size_t g = 0; g < num_bytes; ++g) {
            size_t start = g * 5;
            unpack_5trits(bytes[g], out_trits + start);
        }
        // Zero-pad any remaining trits
        for (size_t i = num_bytes * 5; i < N; ++i)
            out_trits[i] = 1; // value 0
    }

    // Validate byte encoding (must be < 243)
    static bool is_valid_encoding(uint8_t byte) { return byte < TRIT_ENCODINGS; }

    // Initialize lookup tables
    static void init();

    // Precomputed tables
    static const std::array<uint8_t, TRIT_ENCODINGS>& pack_table() { return pack_table_; }
    static const std::array<std::array<uint8_t, 5>, BYTE_ENCODINGS>& unpack_table() { return unpack_table_; }

private:
    static std::array<uint8_t, TRIT_ENCODINGS> pack_table_;
    static std::array<std::array<uint8_t, 5>, BYTE_ENCODINGS> unpack_table_;
    static bool initialized_;
};

// Convenience: byte address for a trit word address
// T20M: 20 trits → ceil(20/5) = 4 bytes, aligned to 8
// T27M: 27 trits → ceil(27/5) = 6 bytes, aligned to 8
inline uint64_t trit_word_to_byte_addr(uint64_t word_addr, size_t trits_per_word) {
    size_t raw_bytes = (trits_per_word + 4) / 5;
    size_t aligned = ((raw_bytes + 7) / 8) * 8;
    return word_addr * aligned;
}

// Trit word size in bytes (aligned)
inline size_t trit_word_byte_size(size_t trits_per_word) {
    size_t raw = (trits_per_word + 4) / 5;
    return ((raw + 7) / 8) * 8;
}

} // namespace triton
