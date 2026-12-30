#pragma once
#include <cstdint>

namespace v86 {
enum class Opcode : std::uint8_t {
    NOP   = 0x00,
    MOVI  = 0x10,
    LOAD  = 0x11,
    STORE = 0x12,
    ADDI  = 0x20,
    SUBI  = 0x21,
    CMP   = 0x22,
    JMP   = 0x30,
    JZ    = 0x31,
    JNZ   = 0x32,
    CALL  = 0x33,
    RET   = 0x34,
    OUT   = 0x40,
    HLT   = 0xFF
};

// SP is the stack pointer; BP, SI and DI are general-purpose registers
// reserved for future addressing and calling-convention features.
enum class Register : std::uint8_t {
    AX = 0, BX, CX, DX, SP, BP, SI, DI, Count
};
}
