# V86

**V86** is a tiny educational virtual computer written in C++20.

The first milestone, **V86-16**, is a deliberately small 16-bit virtual CPU:
- 64 KiB of RAM
- AX, BX, CX and DX registers
- 16-bit instruction pointer and zero flag
- A compact custom instruction set
- Raw binary ROM loading
- Console output and register dump

> V86-16 is a custom educational ISA. It is not an x86 emulator and does not execute x86 binaries.

## Build

Requires CMake 3.20+ and a C++20 compiler.

```sh
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

## Run

```sh
./build/v86
```

The built-in ROM prints `HELLO FROM V86!`.

Load a raw binary ROM with `./build/v86 path/to/program.rom`.

## Instruction set

All multi-byte values are little-endian.

| Opcode | Encoding | Meaning |
|---|---|---|
| `00` | `00` | NOP |
| `10` | `10 reg imm16` | MOVI |
| `11` | `11 reg addr16` | LOAD |
| `12` | `12 reg addr16` | STORE |
| `20` | `20 reg imm16` | ADDI |
| `21` | `21 reg imm16` | SUBI |
| `22` | `22 reg imm16` | CMP |
| `30` | `30 addr16` | JMP |
| `31` | `31 addr16` | JZ |
| `32` | `32 addr16` | JNZ |
| `40` | `40 reg` | OUT (low byte as character) |
| `FF` | `FF` | HLT |

Register IDs: AX=`00`, BX=`01`, CX=`02`, DX=`03`.

Arithmetic wraps at 16 bits. The zero flag is updated by MOVI, LOAD, ADDI and SUBI; CMP sets it when the register equals the immediate value.

## Status

Early prototype. A ROM assembler, richer debugger, stack, interrupts and device model are future work.

## License

MIT. See [LICENSE](LICENSE).
