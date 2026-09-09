#include "ternary_bridge.h"
#include <cstring>

namespace triton {

std::array<uint8_t, TernaryBridge::TRIT_ENCODINGS> TernaryBridge::pack_table_;
std::array<std::array<uint8_t, 5>, TernaryBridge::BYTE_ENCODINGS> TernaryBridge::unpack_table_;
bool TernaryBridge::initialized_ = false;

void TernaryBridge::init() {
    if (initialized_) return;

    // Build pack table: for each 5-trit combination (0..242), compute packed byte
    for (int val = 0; val < static_cast<int>(TRIT_ENCODINGS); ++val) {
        uint8_t byte = 0;
        uint8_t mult = 1;
        int remaining = val;
        for (int i = 0; i < 5; ++i) {
            uint8_t trit = remaining % 3;
            byte += trit * mult;
            mult *= 3;
            remaining /= 3;
        }
        pack_table_[val] = byte;
    }

    // Build unpack table: for each byte value, compute 5 trits
    for (int byte = 0; byte < static_cast<int>(BYTE_ENCODINGS); ++byte) {
        int remaining = byte;
        for (int i = 0; i < 5; ++i) {
            unpack_table_[byte][i] = remaining % 3;
            remaining /= 3;
        }
        // If byte >= 243, the encoded value is invalid;
        // we still unpack it but the user should check is_valid_encoding()
    }

    initialized_ = true;
}

uint8_t TernaryBridge::pack_5trits(const uint8_t* trits) {
    if (!initialized_) init();
    // Compute index into pack table: sum_{i=0}^{4} trits[i] * 3^i
    uint8_t index = trits[0] + 3 * trits[1] + 9 * trits[2] + 27 * trits[3] + 81 * trits[4];
    return pack_table_[index];
}

void TernaryBridge::unpack_5trits(uint8_t byte, uint8_t* out_trits) {
    if (!initialized_) init();
    std::memcpy(out_trits, unpack_table_[byte].data(), 5);
}

} // namespace triton
