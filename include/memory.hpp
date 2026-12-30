#pragma once
#include <array>
#include <cstddef>
#include <cstdint>

namespace v86 {
class Memory {
public:
    static constexpr std::size_t Size = 64 * 1024;
    std::uint8_t read8(std::uint16_t address) const;
    void write8(std::uint16_t address, std::uint8_t value);
    std::uint16_t read16(std::uint16_t address) const;
    void write16(std::uint16_t address, std::uint16_t value);
    void load(const std::uint8_t* bytes, std::size_t length, std::uint16_t offset = 0);
    void clear();
private:
    std::array<std::uint8_t, Size> data_{};
};
}
