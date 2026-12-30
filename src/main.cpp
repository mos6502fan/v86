#include "cpu.hpp"
#include "instruction.hpp"
#include "memory.hpp"
#include <cstdint>
#include <fstream>
#include <iostream>
#include <iterator>
#include <string>
#include <vector>

using namespace v86;

static std::vector<std::uint8_t> demoRom() {
    const std::string message = "HELLO FROM V86!\n";
    std::vector<std::uint8_t> rom;
    for (unsigned char ch : message) {
        rom.push_back(static_cast<std::uint8_t>(Opcode::MOVI));
        rom.push_back(static_cast<std::uint8_t>(Register::AX));
        rom.push_back(ch);
        rom.push_back(0x00);
        rom.push_back(static_cast<std::uint8_t>(Opcode::OUT));
        rom.push_back(static_cast<std::uint8_t>(Register::AX));
    }
    rom.push_back(static_cast<std::uint8_t>(Opcode::HLT));
    return rom;
}

int main(int argc, char** argv) {
    try {
        std::vector<std::uint8_t> rom;
        if (argc > 2 || (argc == 2 && std::string(argv[1]) == "--help")) {
            std::cout << "Usage: v86 [program.rom]\n";
            return argc > 2 ? 2 : 0;
        }
        if (argc == 2) {
            std::ifstream file(argv[1], std::ios::binary);
            if (!file) { std::cerr << "Could not open ROM: " << argv[1] << '\n'; return 1; }
            rom.assign(std::istreambuf_iterator<char>(file), {});
            if (rom.empty()) { std::cerr << "ROM is empty\n"; return 1; }
            if (rom.size() > Memory::Size) { std::cerr << "ROM exceeds 64 KiB memory\n"; return 1; }
            std::cout << "[V86] Loading ROM: " << argv[1] << " (" << rom.size() << " bytes)\n";
        } else {
            rom = demoRom();
            std::cout << "[V86] Running built-in demo ROM\n";
        }

        Memory memory;
        memory.load(rom.data(), rom.size());
        CPU cpu(memory, std::cout);
        cpu.run();
        std::cout << "\n[V86] CPU halted. ";
        cpu.dump(std::cout);
        return 0;
    } catch (const std::exception& ex) {
        std::cerr << "[V86] Fatal: " << ex.what() << '\n';
        return 1;
    }
}
