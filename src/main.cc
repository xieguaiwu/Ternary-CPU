#include <iostream>
#include <fstream>
#include <vector>
#include <cstring>
#include <getopt.h>

#include "isa/insn.h"
#include "isa/isa_factory.h"
#include "alu/alu_base.h"
#include "alu/ternary_alu.h"
#include "mem/ternary_bridge.h"
#include "util/trit_word.h"

using namespace triton;

static void print_help(const char* prog) {
    std::cerr << "TritonSim v0.3 — Ternary vs Binary CPU Simulator\n"
              << "Usage: " << prog << " [options]\n\n"
              << "Options:\n"
              << "  -i, --isa TYPE      ISA type: rv32i, t20m, t27m (default: rv32i)\n"
              << "  -p, --program FILE  Load program binary\n"
              << "  -n, --insns NUM     Run NUM instructions (0 = until HALT)\n"
              << "  -c, --cycles NUM    Run NUM cycles\n"
              << "  -w, --warmup NUM    Warmup instructions before measurement\n"
              << "  -v, --verbose       Verbose output\n"
              << "  -h, --help          Show this help\n\n"
              << "Examples:\n"
              << "  " << prog << " --isa rv32i --program test.bin --insns 1000000\n"
              << "  " << prog << " --isa t20m --program test_t20.bin --verbose\n";
}

int main(int argc, char** argv) {
    // Parse arguments
    IsaType isa = IsaType::RV32I;
    std::string program_path;
    uint64_t max_insns = 0;
    uint64_t max_cycles = 0;
    uint64_t warmup_insns = 0;
    bool verbose = false;

    static struct option long_opts[] = {
        {"isa",     required_argument, nullptr, 'i'},
        {"program", required_argument, nullptr, 'p'},
        {"insns",   required_argument, nullptr, 'n'},
        {"cycles",  required_argument, nullptr, 'c'},
        {"warmup",  required_argument, nullptr, 'w'},
        {"verbose", no_argument,       nullptr, 'v'},
        {"help",    no_argument,       nullptr, 'h'},
        {nullptr, 0, nullptr, 0}
    };

    int opt;
    while ((opt = getopt_long(argc, argv, "i:p:n:c:w:vh", long_opts, nullptr)) != -1) {
        switch (opt) {
            case 'i': {
                std::string s(optarg);
                if (s == "rv32i" || s == "RV32I") isa = IsaType::RV32I;
                else if (s == "t20m" || s == "T20M") isa = IsaType::T20M;
                else if (s == "t27m" || s == "T27M") isa = IsaType::T27M;
                else { std::cerr << "Unknown ISA: " << s << "\n"; return 1; }
                break;
            }
            case 'p': program_path = optarg; break;
            case 'n': max_insns = std::stoull(optarg); break;
            case 'c': max_cycles = std::stoull(optarg); break;
            case 'w': warmup_insns = std::stoull(optarg); break;
            case 'v': verbose = true; break;
            case 'h': print_help(argv[0]); return 0;
            default: print_help(argv[0]); return 1;
        }
    }

    // Initialize components
    TernaryBridge::init();
    auto decoder = create_decoder(isa);
    auto alu = AluBase::create(
        isa != IsaType::RV32I,
        isa == IsaType::T20M ? 20 : (isa == IsaType::T27M ? 27 : 0)
    );

    // Initialize registers and PC
    std::array<uint64_t, 32> regs{};
    uint64_t pc = 0;
    uint64_t cycle = 0;
    uint64_t insn_count = 0;

    // Allocate memory (64 MB)
    constexpr size_t MEM_SIZE = 64 * 1024 * 1024;
    std::vector<uint8_t> memory(MEM_SIZE, 0);

    // Load program
    if (!program_path.empty()) {
        std::ifstream f(program_path, std::ios::binary);
        if (!f) { std::cerr << "Cannot open: " << program_path << "\n"; return 1; }
        f.read(reinterpret_cast<char*>(memory.data()), MEM_SIZE);
        std::cout << "Loaded " << f.gcount() << " bytes from " << program_path << "\n";
    }

    bool running = true;
    bool warmup_done = false;

    std::cout << "TritonSim: ISA=" << decoder->name()
              << "  ALU=" << alu->name() << "\n\n";

    // Run loop
    while (running) {
        // Fetch instruction bytes
        uint64_t raw_insn = 0;
        uint8_t insn_len = decoder->insn_length(0);
        for (uint8_t i = 0; i < insn_len; ++i) {
            if (pc + i < MEM_SIZE)
                raw_insn |= static_cast<uint64_t>(memory[pc + i]) << (i * 8);
        }

        // Decode
        auto insn = decoder->decode(raw_insn, pc);
        if (!insn.is_valid) {
            std::cerr << "Illegal instruction at PC=0x" << std::hex << pc << "\n";
            break;
        }

        if (insn.mnemonic == "HALT") {
            running = false;
            if (verbose) std::cout << "HALT at PC=0x" << std::hex << pc << "\n";
            break;
        }

        if (verbose) {
            std::cout << "0x" << std::hex << pc << ": " << insn.mnemonic
                      << " rd=x" << insn.rd << " rs1=x" << insn.rs1
                      << " rs2=x" << insn.rs2 << " imm=" << std::dec << insn.immediate << "\n";
        }

        // Register read
        uint64_t rs1_val = (insn.rs1 < 32) ? regs[insn.rs1] : 0;
        uint64_t rs2_val = (insn.rs2 < 32) ? regs[insn.rs2] : 0;

        // Execute
        AluInput alu_in;
        alu_in.rs1_val = rs1_val;
        alu_in.rs2_val = rs2_val;
        alu_in.immediate = insn.immediate;
        alu_in.use_immediate = (insn.format == InsnFormat::I_TYPE || insn.format == InsnFormat::U_TYPE);
        alu_in.is_ternary_mode = (isa != IsaType::RV32I);

        // Map mnemonic to AluOp
        auto map_mnemonic = [](const std::string& m) -> AluOp {
            if (m == "ADD") return AluOp::ADD; if (m == "SUB") return AluOp::SUB;
            if (m == "MUL") return AluOp::MUL; if (m == "DIV") return AluOp::DIV;
            if (m == "MOD") return AluOp::MOD; if (m == "ABS") return AluOp::ABS;
            if (m == "NEG") return AluOp::NEG; if (m == "SIGN") return AluOp::SIGN;
            if (m == "AND") return AluOp::AND_; if (m == "OR") return AluOp::OR_;
            if (m == "XOR") return AluOp::XOR_; if (m == "NOT") return AluOp::NOT_;
            if (m == "NAND") return AluOp::NAND_; if (m == "NOR") return AluOp::NOR_;
            if (m == "SLL") return AluOp::SLL; if (m == "SRL") return AluOp::SRL;
            if (m == "SRA") return AluOp::SRA;
            if (m == "ROTL") return AluOp::ROTL; if (m == "ROTR") return AluOp::ROTR;
            if (m == "CMPEQ") return AluOp::CMPEQ; if (m == "CMPLT") return AluOp::CMPLT;
            if (m == "CMPLE") return AluOp::CMPLE; if (m == "CMPNE") return AluOp::CMPNE;
            if (m == "CMPGE") return AluOp::CMPGE; if (m == "CMPGT") return AluOp::CMPGT;
            if (m == "SLT") return AluOp::SLT; if (m == "SLTU") return AluOp::SLTU;
            if (m == "MOV") return AluOp::MOV; if (m == "SWAP") return AluOp::SWAP;
            if (m == "INC") return AluOp::INC; if (m == "DEC") return AluOp::DEC;
            if (m == "NOP") return AluOp::NOP;
            if (m == "ADDI" || m == "SLTI" || m == "SLTIU") return AluOp::ADD;
                if (m == "XORI") return AluOp::XOR_;
                if (m == "ORI")  return AluOp::OR_;
                if (m == "ANDI") return AluOp::AND_;
                if (m == "SLLI") return AluOp::SLL;
                if (m == "SRLI") return AluOp::SRL;
                if (m == "SRAI") return AluOp::SRA;
            if (m == "LUI" || m == "AUIPC") return AluOp::MOV;
            return AluOp::UNKNOWN;
        };

        if (insn.is_branch()) {
            // Branch handling
            int64_t taken_imm = (insn.mnemonic == "JAL" || insn.mnemonic == "JMP") ? insn.immediate : 0;
            if (insn.mnemonic == "BEQ" || insn.mnemonic == "BNE" ||
                insn.mnemonic == "BLT" || insn.mnemonic == "BGE") {
                // Compare registers (handle both binary and ternary modes)
                int64_t r1, r2;
                if (isa != IsaType::RV32I) {
                    // Unpack ternary register values
                    TritWord<27> tw1, tw2;
                    for (int i = 0; i < 27; ++i) {
                        tw1.raw(i) = (rs1_val >> (2 * i)) & 0x3;
                        tw2.raw(i) = (rs2_val >> (2 * i)) & 0x3;
                    }
                    r1 = tw1.to_int64();
                    r2 = tw2.to_int64();
                } else {
                    r1 = static_cast<int64_t>(rs1_val);
                    r2 = static_cast<int64_t>(rs2_val);
                }
                bool taken = false;
                if (insn.mnemonic == "BEQ")  taken = (r1 == r2);
                if (insn.mnemonic == "BNE")  taken = (r1 != r2);
                if (insn.mnemonic == "BLT")  taken = (r1 < r2);
                if (insn.mnemonic == "BGE")  taken = (r1 >= r2);
                taken_imm = taken ? insn.immediate : insn_len;
                if (verbose && taken) std::cout << "  → Branch taken to 0x" << std::hex << (pc + taken_imm) << "\n";
            }
            // JAL/JMP: save return address and jump
            if (insn.mnemonic == "JAL" || insn.mnemonic == "JMP") {
                if (insn.rd > 0 && insn.rd < 32)
                    regs[insn.rd] = pc + insn_len;
            }
            if (insn.mnemonic == "JALR") {
                if (insn.rd > 0 && insn.rd < 32)
                    regs[insn.rd] = pc + insn_len;
                // JALR target: (rs1 + imm) with LSB cleared for RV32I alignment
                taken_imm = (rs1_val + insn.immediate);
                if (isa == IsaType::RV32I)
                    taken_imm &= ~1ull;  // 2-byte alignment for RV32I
            }
            // Update PC: if branch not taken, fall through to next instruction
            if (insn.mnemonic == "JAL" || insn.mnemonic == "JMP") {
                pc += taken_imm;
            } else {
                pc += (taken_imm != 0) ? taken_imm : insn_len;
            }
        } else if (insn.is_load()) {
            // Load — for RV32I, sign-extend 32-bit loads to 64-bit
            uint64_t addr = rs1_val + insn.immediate;
            if (addr + 4 <= MEM_SIZE) {
                int32_t data32 = *reinterpret_cast<int32_t*>(&memory[addr]);
                regs[insn.rd] = static_cast<int64_t>(data32);  // sign-extend
            }
            pc += insn_len;
        } else if (insn.is_store()) {
            // Store
            uint64_t addr = rs1_val + insn.immediate;
            if (addr + 4 <= MEM_SIZE) {
                *reinterpret_cast<uint64_t*>(&memory[addr]) = rs2_val;
            }
            pc += insn_len;
        } else if (insn.mnemonic == "ECALL" || insn.mnemonic == "EBREAK") {
            // System calls (always handled, not just verbose)
            if (insn.mnemonic == "ECALL" && isa == IsaType::RV32I) {
                uint64_t a7 = regs[17]; // a7
                if (a7 == 1) std::cout << std::dec << regs[10]; // a0
                else if (a7 == 4) {
                    uint64_t str_addr = regs[10];
                    while (str_addr < MEM_SIZE && memory[str_addr] != 0)
                        std::cout << static_cast<char>(memory[str_addr++]);
                }
                else if (a7 == 10 || a7 == 93) running = false;
            }
            pc += insn_len;
        } else {
            // ALU operation (including NOP, HALT, and standard arithmetic)
            alu_in.op = map_mnemonic(insn.mnemonic);
            auto alu_out = alu->execute(alu_in);

            // Write back
            if (insn.rd > 0 && insn.rd < 32) {
                regs[insn.rd] = alu_out.result;
            }
            pc += insn_len;
        }

        cycle++;
        insn_count++;

        if (max_insns > 0 && insn_count >= max_insns) running = false;
        if (max_cycles > 0 && cycle >= max_cycles) running = false;
    }

    // Print results
    std::cout << "\n=== Results ===\n"
              << "ISA:        " << decoder->name() << "\n"
              << "Cycles:     " << cycle << "\n"
              << "Insns:      " << insn_count << "\n"
              << "CPI:        " << (insn_count > 0 ? (double)cycle / insn_count : 0.0) << "\n"
              << "Registers:\n";
    for (int i = 0; i < 16; ++i) {
        std::cout << "  x" << i << "=0x" << std::hex << regs[i] << std::dec;
        if (i % 4 == 3) std::cout << "\n";
    }
    std::cout << "\n";

    return 0;
}
