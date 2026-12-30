#include "cpu.hpp"
#include <iomanip>
#include <ostream>
#include <stdexcept>
#include <string>

namespace v86 {
CPU::CPU(Memory& memory, std::ostream& output) : memory_(memory), output_(output) { reset(); }

void CPU::reset(std::uint16_t entry) {
    registers_.fill(0);
    registers_[static_cast<std::size_t>(Register::SP)] = 0xFFFE;
    ip_ = entry;
    zero_ = false;
    halted_ = false;
}

std::uint8_t CPU::fetch8() {
    const auto value = memory_.read8(ip_);
    ip_ = static_cast<std::uint16_t>(ip_ + 1);
    return value;
}
std::uint16_t CPU::fetch16() {
    const auto lo = fetch8();
    const auto hi = fetch8();
    return static_cast<std::uint16_t>(lo | (static_cast<std::uint16_t>(hi) << 8));
}
void CPU::push16(std::uint16_t value) {
    auto& sp = registers_[static_cast<std::size_t>(Register::SP)];
    if (sp < 2) throw std::runtime_error("Stack overflow");
    sp = static_cast<std::uint16_t>(sp - 2);
    memory_.write16(sp, value);
}
std::uint16_t CPU::pop16() {
    auto& sp = registers_[static_cast<std::size_t>(Register::SP)];
    if (sp > 0xFFFC) throw std::runtime_error("Stack underflow");
    const auto value = memory_.read16(sp);
    sp = static_cast<std::uint16_t>(sp + 2);
    return value;
}
void CPU::setZero(std::uint16_t value) { zero_ = (value == 0); }

void CPU::step() {
    if (halted_) return;
    const auto opcode = static_cast<Opcode>(fetch8());
    switch (opcode) {
    case Opcode::NOP: break;
    case Opcode::MOVI: {
        const auto r = fetch8(); const auto value = fetch16();
        if (r >= static_cast<std::uint8_t>(Register::Count)) throw std::runtime_error("Invalid register");
        setReg(static_cast<Register>(r), value); setZero(value); break;
    }
    case Opcode::LOAD: {
        const auto r = fetch8(); const auto address = fetch16();
        if (r >= static_cast<std::uint8_t>(Register::Count)) throw std::runtime_error("Invalid register");
        const auto value = memory_.read16(address);
        setReg(static_cast<Register>(r), value); setZero(value); break;
    }
    case Opcode::STORE: {
        const auto r = fetch8(); const auto address = fetch16();
        if (r >= static_cast<std::uint8_t>(Register::Count)) throw std::runtime_error("Invalid register");
        memory_.write16(address, reg(static_cast<Register>(r))); break;
    }
    case Opcode::ADDI: {
        const auto r = fetch8(); const auto imm = fetch16();
        if (r >= static_cast<std::uint8_t>(Register::Count)) throw std::runtime_error("Invalid register");
        const auto value = static_cast<std::uint16_t>(reg(static_cast<Register>(r)) + imm);
        setReg(static_cast<Register>(r), value); setZero(value); break;
    }
    case Opcode::SUBI: {
        const auto r = fetch8(); const auto imm = fetch16();
        if (r >= static_cast<std::uint8_t>(Register::Count)) throw std::runtime_error("Invalid register");
        const auto value = static_cast<std::uint16_t>(reg(static_cast<Register>(r)) - imm);
        setReg(static_cast<Register>(r), value); setZero(value); break;
    }
    case Opcode::CMP: {
        const auto r = fetch8(); const auto imm = fetch16();
        if (r >= static_cast<std::uint8_t>(Register::Count)) throw std::runtime_error("Invalid register");
        zero_ = (reg(static_cast<Register>(r)) == imm); break;
    }
    case Opcode::JMP: ip_ = fetch16(); break;
    case Opcode::JZ: { const auto address = fetch16(); if (zero_) ip_ = address; break; }
    case Opcode::JNZ: { const auto address = fetch16(); if (!zero_) ip_ = address; break; }
    case Opcode::CALL: { const auto address = fetch16(); push16(ip_); ip_ = address; break; }
    case Opcode::RET: ip_ = pop16(); break;
    case Opcode::OUT: {
        const auto r = fetch8();
        if (r >= static_cast<std::uint8_t>(Register::Count)) throw std::runtime_error("Invalid register");
        output_.put(static_cast<char>(reg(static_cast<Register>(r)) & 0xFF)); break;
    }
    case Opcode::HLT: halted_ = true; break;
    default:
        throw std::runtime_error("Unknown opcode at address " + std::to_string(static_cast<unsigned>(ip_ - 1)));
    }
}

void CPU::run(std::uint64_t max_steps) {
    std::uint64_t steps = 0;
    while (!halted_ && steps < max_steps) { step(); ++steps; }
    if (!halted_) throw std::runtime_error("Execution limit reached (possible infinite loop)");
}

void CPU::dump(std::ostream& out) const {
    out << std::hex << std::uppercase << std::setfill('0')
        << "AX=" << std::setw(4) << reg(Register::AX)
        << " BX=" << std::setw(4) << reg(Register::BX)
        << " CX=" << std::setw(4) << reg(Register::CX)
        << " DX=" << std::setw(4) << reg(Register::DX)
        << " SP=" << std::setw(4) << reg(Register::SP)
        << " BP=" << std::setw(4) << reg(Register::BP)
        << " SI=" << std::setw(4) << reg(Register::SI)
        << " DI=" << std::setw(4) << reg(Register::DI)
        << " IP=" << std::setw(4) << ip_
        << " ZF=" << (zero_ ? 1 : 0)
        << " HALT=" << (halted_ ? 1 : 0) << '\n';
}
}
