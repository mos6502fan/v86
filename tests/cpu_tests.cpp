#include "cpu.hpp"
#include "instruction.hpp"
#include "memory.hpp"
#include <cassert>
#include <sstream>
#include <vector>

using namespace v86;

int main() {
    Memory memory;
    std::ostringstream output;
    CPU cpu(memory, output);

    // MOVI AX, 7; ADDI AX, 5; HLT
    const std::vector<std::uint8_t> program = {
        0x10, 0x00, 0x07, 0x00,
        0x20, 0x00, 0x05, 0x00,
        0xFF
    };
    memory.load(program.data(), program.size());
    cpu.run();

    assert(cpu.halted());
    assert(cpu.reg(Register::AX) == 12);
    assert(!cpu.zeroFlag());
    return 0;
}
