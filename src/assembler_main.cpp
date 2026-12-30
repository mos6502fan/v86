#include "assembler.hpp"
#include <fstream>
#include <iostream>
#include <iterator>
#include <stdexcept>
#include <string>

int main(int argc, char** argv) {
    if (argc != 3 || std::string(argv[1]) == "--help") {
        std::cout << "Usage: v86asm input.asm output.rom\n";
        return argc == 2 ? 0 : 2;
    }
    try {
        std::ifstream input(argv[1]);
        if (!input) throw std::runtime_error("Could not open source file: " + std::string(argv[1]));
        const std::string source((std::istreambuf_iterator<char>(input)), {});
        const auto bytes = v86::assemble(source);
        if (bytes.empty()) throw std::runtime_error("Assembly produced an empty ROM");
        std::ofstream output(argv[2], std::ios::binary);
        if (!output) throw std::runtime_error("Could not create ROM: " + std::string(argv[2]));
        output.write(reinterpret_cast<const char*>(bytes.data()), static_cast<std::streamsize>(bytes.size()));
        if (!output) throw std::runtime_error("Failed while writing ROM");
        std::cout << "[V86ASM] Wrote " << bytes.size() << " bytes to " << argv[2] << '\n';
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "[V86ASM] Error: " << e.what() << '\n';
        return 1;
    }
}
