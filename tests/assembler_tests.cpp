#include "assembler.hpp"
#include <cassert>
#include <cstdint>
#include <vector>

int main() {
    const auto code = v86::assemble(
        "start:\n"
        "  MOVI AX, 65\n"
        "  OUT AX\n"
        "  CALL done\n"
        "  JMP start\n"
        "done:\n"
        "  HLT\n");
    const std::vector<std::uint8_t> expected = {
        0x10,0x00,0x41,0x00, 0x40,0x00, 0x33,0x0D,0x00,
        0x30,0x00,0x00, 0xFF
    };
    assert(code == expected);
    const auto data = v86::assemble("DB \"OK\", 0x0A\n");
    assert((data == std::vector<std::uint8_t>{'O','K',0x0A}));
    return 0;
}
