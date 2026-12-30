#include "memory.hpp"
#include <algorithm>
#include <stdexcept>

namespace v86 {
std::uint8_t Memory::read8(std::uint16_t address) const { return data_[address]; }
void Memory::write8(std::uint16_t address, std::uint8_t value) { data_[address] = value; }

std::uint16_t Memory::read16(std::uint16_t address) const {
    const auto lo = read8(address);
    const auto hi = read8(static_cast<std::uint16_t>(address + 1));
    return static_cast<std::uint16_t>(lo | (static_cast<std::uint16_t>(hi) << 8));
}

void Memory::write16(std::uint16_t address, std::uint16_t value) {
    write8(address, static_cast<std::uint8_t>(value & 0xFF));
    write8(static_cast<std::uint16_t>(address + 1), static_cast<std::uint8_t>(value >> 8));
}

void Memory::load(const std::uint8_t* bytes, std::size_t length, std::uint16_t offset) {
    if (length > Size - offset) throw std::out_of_range("ROM does not fit in memory");
    if (length != 0) std::copy(bytes, bytes + length, data_.begin() + offset);
}
void Memory::clear() { data_.fill(0); }
}
