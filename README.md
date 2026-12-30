# V86

**V86** is a tiny educational virtual computer written in C++20.

**V86-16** is a custom 16-bit virtual CPU (not an x86 emulator):
- 64 KiB RAM and 16-bit little-endian words
- AX, BX, CX, DX, SP, BP, SI and DI registers
- 16-bit instruction pointer and zero flag
- Stack with CALL / RET
- Raw binary ROM loader and a two-pass assembler
- Console output and register dump

## Build (Windows / Visual Studio or other C++20 toolchain)

```sh
cmake -S . -B build
cmake --build build --config Debug
ctest --test-dir build -C Debug --output-on-failure
```

## Assemble and run a program

```sh
build/Debug/v86asm examples/hello.asm hello.rom
build/Debug/v86.exe hello.rom
```

On single-configuration generators, executables are usually under `build/` instead of `build/Debug/`.

Run the built-in demonstration with `v86.exe` and no arguments.

## Assembly language

- One instruction per line; mnemonics and register names are case-insensitive.
- Labels end in a colon and can be used as JMP/JZ/JNZ/CALL targets.
- Numbers are decimal or hexadecimal with a `0x` prefix.
- Use commas between operands.
- `DB` emits bytes; quoted strings are supported.
- `; ` starts a comment.

Example:

```asm
start:
    MOVI AX, 72
    OUT AX
    MOVI AX, 105
    OUT AX
    MOVI AX, 10
    OUT AX
    HLT
```

## Instruction set

All multi-byte values are little-endian.

| Opcode | Encoding | Meaning |
|---|---|---|
| 00 | 00 | NOP |
| 10 | 10 reg imm16 | MOVI |
| 11 | 11 reg addr16 | LOAD |
| 12 | 12 reg addr16 | STORE |
| 20 | 20 reg imm16 | ADDI |
| 21 | 21 reg imm16 | SUBI |
| 22 | 22 reg imm16 | CMP |
| 30 | 30 addr16 | JMP |
| 31 | 31 addr16 | JZ |
| 32 | 32 addr16 | JNZ |
| 33 | 33 addr16 | CALL (pushes return IP) |
| 34 | 34 | RET (pops return IP) |
| 40 | 40 reg | OUT (low byte as character) |
| FF | FF | HLT |

Register IDs: AX=0, BX=1, CX=2, DX=3, SP=4, BP=5, SI=6, DI=7.
The stack grows downward from SP=FFFE. CALL stores the return address as a little-endian word. RET restores it. Arithmetic wraps at 16 bits. ZF is updated by MOVI, LOAD, ADDI and SUBI; CMP sets it when the register equals the immediate.

## ROM loading

`v86 program.rom` loads a raw binary image at address 0000. ROMs must be non-empty and no larger than 64 KiB. Execution stops at HLT or the default instruction limit.

## License

MIT. See [LICENSE](LICENSE).
