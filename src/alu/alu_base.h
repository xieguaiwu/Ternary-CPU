#pragma once

#include <cstdint>
#include <string>
#include <functional>
#include <unordered_map>
#include <memory>

namespace triton {

// ALU operation types for both binary (RV32I) and ternary (T20M/T27M) modes
enum class AluOp : uint8_t {
    // Arithmetic
    ADD, SUB, MUL, DIV, MOD,
    ABS, NEG, SIGN,
    INC, DEC,
    // Logical (ternary: AND=min, OR=max, NOT=negate)
    AND_, OR_, XOR_, NOT_, NAND_, NOR_,
    // Shift
    SLL, SRL, SRA,
    ROTL, ROTR,
    // Comparison
    CMPEQ, CMPLT, CMPLE, CMPNE, CMPGE, CMPGT,
    // Set-less-than (for RV32I)
    SLT, SLTU,
    // Move
    MOV, SWAP,
    // Special
    NOP, HALT, TRAP, RTI,
    UNKNOWN
};

// Get string name for an AluOp
inline const char* alu_op_name(AluOp op) {
    static const std::unordered_map<AluOp, const char*> names = {
        {AluOp::ADD, "ADD"}, {AluOp::SUB, "SUB"}, {AluOp::MUL, "MUL"},
        {AluOp::DIV, "DIV"}, {AluOp::MOD, "MOD"}, {AluOp::ABS, "ABS"},
        {AluOp::NEG, "NEG"}, {AluOp::SIGN, "SIGN"}, {AluOp::INC, "INC"},
        {AluOp::DEC, "DEC"}, {AluOp::AND_, "AND"}, {AluOp::OR_, "OR"},
        {AluOp::XOR_, "XOR"}, {AluOp::NOT_, "NOT"}, {AluOp::NAND_, "NAND"},
        {AluOp::NOR_, "NOR"}, {AluOp::SLL, "SLL"}, {AluOp::SRL, "SRL"},
        {AluOp::SRA, "SRA"}, {AluOp::ROTL, "ROTL"}, {AluOp::ROTR, "ROTR"},
        {AluOp::CMPEQ, "CMPEQ"}, {AluOp::CMPLT, "CMPLT"}, {AluOp::CMPLE, "CMPLE"},
        {AluOp::CMPNE, "CMPNE"}, {AluOp::CMPGE, "CMPGE"}, {AluOp::CMPGT, "CMPGT"},
        {AluOp::SLT, "SLT"}, {AluOp::SLTU, "SLTU"},
        {AluOp::MOV, "MOV"}, {AluOp::SWAP, "SWAP"},
        {AluOp::NOP, "NOP"}, {AluOp::HALT, "HALT"},
        {AluOp::TRAP, "TRAP"}, {AluOp::RTI, "RTI"},
    };
    auto it = names.find(op);
    return (it != names.end()) ? it->second : "UNKNOWN";
}

struct AluInput {
    uint64_t rs1_val = 0;        // Source register 1 (raw bits, or packed trits)
    uint64_t rs2_val = 0;        // Source register 2
    uint64_t immediate = 0;      // Immediate value (sign-extended)
    AluOp op = AluOp::UNKNOWN;
    bool use_immediate = false;  // I-type instruction (use imm instead of rs2)
    bool is_ternary_mode = false;// Ternary operation (trit-packed values)
    uint8_t trits_per_reg = 20;  // 20 for T20M, 27 for T27M, 0 for RV32I

    // For RV32I: additional funct info
    uint8_t funct3 = 0;
    uint8_t funct7 = 0;
};

struct AluOutput {
    uint64_t result = 0;    // Result (raw bits, or packed trits)
    bool overflow = false;  // Arithmetic overflow
    bool zero = false;      // Result is zero
    bool negative = false;  // Result is negative
    int8_t sign = 0;        // -1, 0, or +1 (for ternary comparison)
};

// Abstract ALU interface
class AluBase {
public:
    virtual ~AluBase() = default;

    // Execute a single ALU operation
    virtual AluOutput execute(const AluInput& input) = 0;

    // Name of this ALU implementation
    virtual const char* name() const = 0;

    // Get estimated gate count (for energy modeling)
    virtual uint64_t estimated_gate_count() const = 0;

    // Factory method
    static std::unique_ptr<AluBase> create(bool ternary_mode, uint8_t trits_per_reg = 20);
};

} // namespace triton
