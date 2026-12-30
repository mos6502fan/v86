#include "cpu.hpp"
#include "instruction.hpp"
#include "memory.hpp"
#include <cassert>
#include <sstream>
#include <stdexcept>
#include <vector>

using namespace v86;

static void execute(const std::vector<std::uint8_t>& code, CPU& cpu, Memory& memory) {
    memory.clear();
    memory.load(code.data(), code.size());
    cpu.reset();
    cpu.run();
}

int main() {
    Memory memory;
    std::ostringstream output;
    CPU cpu(memory, output);

    // MOVI, ADDI, SUBI, CMP and 16-bit wraparound.
    execute({0x10,0x00,0x07,0x00, 0x20,0x00,0x05,0x00,
             0x21,0x00,0x02,0x00, 0x22,0x00,0x0A,0x00, 0xFF}, cpu, memory);
    assert(cpu.reg(Register::AX) == 10 && cpu.zeroFlag());

    execute({0x10,0x01,0xFF,0xFF, 0x20,0x01,0x01,0x00, 0xFF}, cpu, memory);
    assert(cpu.reg(Register::BX) == 0 && cpu.zeroFlag());

    // LOAD / STORE use little-endian 16-bit words.
    execute({0x10,0x00,0x34,0x12, 0x12,0x00,0x00,0x20,
             0x11,0x02,0x00,0x20, 0xFF}, cpu, memory);
    assert(memory.read16(0x2000) == 0x1234);
    assert(cpu.reg(Register::CX) == 0x1234);

    // NOP and OUT.
    execute({0x00,0x10,0x00,0x41,0x00,0x40,0x00,0xFF}, cpu, memory);
    assert(output.str() == "A");

    // JZ is taken, JNZ is not taken when ZF=1.
    execute({0x10,0x00,0x00,0x00, 0x31,0x0B,0x00,
             0x10,0x01,0x11,0x11, 0x10,0x01,0x22,0x22, 0x32,0x16,0x00, 0xFF}, cpu, memory);
    assert(cpu.reg(Register::BX) == 0x2222);

    // JNZ is taken when CMP makes ZF=0.
    execute({0x10,0x00,0x01,0x00, 0x22,0x00,0x02,0x00,
             0x32,0x0D,0x00, 0x10,0x01,0x11,0x11,
             0x10,0x01,0x22,0x22, 0xFF}, cpu, memory);
    assert(cpu.reg(Register::BX) == 0x2222);

    // CALL/RET preserve the return address and restore SP.
    execute({0x33,0x06,0x00, 0xFF, 0x00,0x00,
             0x10,0x03,0x2A,0x00, 0x34}, cpu, memory);
    assert(cpu.reg(Register::DX) == 42);
    assert(cpu.reg(Register::SP) == 0xFFFE);

    // All additional registers are writable.
    execute({0x10,0x04,0x00,0x80, 0x10,0x05,0x11,0x11,
             0x10,0x06,0x22,0x22, 0x10,0x07,0x33,0x33, 0xFF}, cpu, memory);
    assert(cpu.reg(Register::SP) == 0x8000);
    assert(cpu.reg(Register::BP) == 0x1111);
    assert(cpu.reg(Register::SI) == 0x2222);
    assert(cpu.reg(Register::DI) == 0x3333);

    // Invalid opcodes and execution limits are reported.
    memory.clear();
    const std::uint8_t bad[] = {0xFE};
    memory.load(bad, sizeof bad);
    cpu.reset();
    bool threw = false;
    try { cpu.step(); } catch (const std::runtime_error&) { threw = true; }
    assert(threw);

    memory.clear();
    const std::uint8_t loop[] = {0x30,0x00,0x00};
    memory.load(loop, sizeof loop);
    cpu.reset();
    threw = false;
    try { cpu.run(5); } catch (const std::runtime_error&) { threw = true; }
    assert(threw);

    return 0;
}
