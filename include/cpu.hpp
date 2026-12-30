#pragma once
#include "instruction.hpp"
#include "memory.hpp"
#include <array>
#include <cstdint>
#include <iosfwd>

namespace v86 {
class CPU {
public:
    explicit CPU(Memory& memory, std::ostream& output);
    void reset(std::uint16_t entry = 0x0000);
    void step();
    void run(std::uint64_t max_steps = 1'000'000);
    bool halted() const { return halted_; }
    std::uint16_t reg(Register r) const { return registers_[static_cast<std::size_t>(r)]; }
    void setReg(Register r, std::uint16_t value) { registers_[static_cast<std::size_t>(r)] = value; }
    std::uint16_t ip() const { return ip_; }
    bool zeroFlag() const { return zero_; }
    void dump(std::ostream& out) const;
private:
    std::uint8_t fetch8();
    std::uint16_t fetch16();
    void push16(std::uint16_t value);
    std::uint16_t pop16();
    void setZero(std::uint16_t value);
    Memory& memory_;
    std::ostream& output_;
    std::array<std::uint16_t, static_cast<std::size_t>(Register::Count)> registers_{};
    std::uint16_t ip_{0};
    bool zero_{false};
    bool halted_{false};
};
}
