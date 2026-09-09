#include <iostream>
#include <cassert>
#include "alu/ternary_alu.h"
#include "alu/alu_base.h"

using namespace triton;

int main() {
    int failures = 0;
    int tests = 0;

    // Initialize ALU tables
    TernaryALU::init_tables();

    // Test 1: Create T20M ALU
    {
        tests++;
        TernaryALU alu(20);
        if (alu.num_trits() != 20) {
            std::cerr << "FAIL: T20M ALU width\n";
            failures++;
        }
    }

    // Test 2: Basic addition (ternary)
    {
        tests++;
        TernaryALU alu(20);

        // Pack 42 into ternary
        TritWord<20> a, b;
        a.from_int64(10);
        b.from_int64(20);

        uint64_t packed_a = 0, packed_b = 0;
        for (size_t i = 0; i < 20; ++i) {
            packed_a |= static_cast<uint64_t>(a.raw(i)) << (2 * i);
            packed_b |= static_cast<uint64_t>(b.raw(i)) << (2 * i);
        }

        AluInput input;
        input.rs1_val = packed_a;
        input.rs2_val = packed_b;
        input.op = AluOp::ADD;
        input.is_ternary_mode = true;
        input.trits_per_reg = 20;

        auto output = alu.execute(input);

        // Unpack result
        TritWord<20> result;
        for (size_t i = 0; i < 20; ++i) {
            result.raw(i) = (output.result >> (2 * i)) & 0x3;
        }

        if (result.to_int64() != 30) {
            std::cerr << "FAIL: 10 + 20 = " << result.to_int64() << " (expected 30)\n";
            failures++;
        }
    }

    // Test 3: Negative addition
    {
        tests++;
        TernaryALU alu(20);

        TritWord<20> a, b;
        a.from_int64(-15);
        b.from_int64(7);

        uint64_t packed_a = 0, packed_b = 0;
        for (size_t i = 0; i < 20; ++i) {
            packed_a |= static_cast<uint64_t>(a.raw(i)) << (2 * i);
            packed_b |= static_cast<uint64_t>(b.raw(i)) << (2 * i);
        }

        AluInput input;
        input.rs1_val = packed_a;
        input.rs2_val = packed_b;
        input.op = AluOp::ADD;
        input.is_ternary_mode = true;
        input.trits_per_reg = 20;

        auto output = alu.execute(input);

        TritWord<20> result;
        for (size_t i = 0; i < 20; ++i)
            result.raw(i) = (output.result >> (2 * i)) & 0x3;

        if (result.to_int64() != -8) {
            std::cerr << "FAIL: -15 + 7 = " << result.to_int64() << " (expected -8)\n";
            failures++;
        }
    }

    // Test 4: AND (min)
    {
        tests++;
        TernaryALU alu(20);

        TritWord<20> a, b;
        a.from_int64(10);   // balanced: 1*9 + 0*3 + 1*1 → trits: +1, 0, +1
        b.from_int64(5);    // balanced: 1*9 + (-1)*3 + (-1)*1? No, 5 = 9 - 3 - 1 = +1,-1,-1

        uint64_t packed_a = 0, packed_b = 0;
        for (size_t i = 0; i < 20; ++i) {
            packed_a |= static_cast<uint64_t>(a.raw(i)) << (2 * i);
            packed_b |= static_cast<uint64_t>(b.raw(i)) << (2 * i);
        }

        AluInput input;
        input.rs1_val = packed_a;
        input.rs2_val = packed_b;
        input.op = AluOp::AND_;
        input.is_ternary_mode = true;
        input.trits_per_reg = 20;

        auto output = alu.execute(input);

        TritWord<20> result;
        for (size_t i = 0; i < 20; ++i)
            result.raw(i) = (output.result >> (2 * i)) & 0x3;

        // AND=min: min(10,5) = 5 (since both positive, min is 5)
        if (result.to_int64() != 5) {
            std::cerr << "FAIL: min(10,5) = " << result.to_int64() << " (expected 5)\n";
            failures++;
        }
    }

    std::cout << "\n=== Ternary ALU Tests ===\n";
    std::cout << "Passed: " << (tests - failures) << "/" << tests << "\n";
    if (failures > 0) {
        std::cout << "FAILURES: " << failures << "\n";
    }
    return failures > 0 ? 1 : 0;
}
