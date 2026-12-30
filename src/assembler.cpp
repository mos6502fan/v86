#include "assembler.hpp"
#include "instruction.hpp"
#include <algorithm>
#include <cctype>
#include <cstdint>
#include <sstream>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <vector>

namespace v86 {
namespace {
struct Line { std::size_t number; std::string label, op, args; std::uint32_t address; };
std::string trim(std::string s) {
    const auto first = s.find_first_not_of(" \t\r\n");
    if (first == std::string::npos) return {};
    const auto last = s.find_last_not_of(" \t\r\n");
    return s.substr(first, last - first + 1);
}
std::string upper(std::string s) {
    std::transform(s.begin(), s.end(), s.begin(), [](unsigned char c){ return static_cast<char>(std::toupper(c)); });
    return s;
}
std::vector<std::string> splitArgs(const std::string& s) {
    std::vector<std::string> out;
    std::string part;
    bool quoted = false;
    for (char c : s) {
        if (c == '"') quoted = !quoted;
        if (c == ',' && !quoted) { out.push_back(trim(part)); part.clear(); }
        else part.push_back(c);
    }
    if (!trim(part).empty()) out.push_back(trim(part));
    return out;
}
std::uint32_t number(const std::string& token) {
    std::size_t used = 0;
    unsigned long value = 0;
    try { value = std::stoul(token, &used, 0); }
    catch (...) { throw std::runtime_error("Invalid number or unknown label: " + token); }
    if (used != token.size() || value > 0xFFFF) throw std::runtime_error("Value out of 16-bit range: " + token);
    return static_cast<std::uint32_t>(value);
}
std::uint32_t valueOf(const std::string& token, const std::unordered_map<std::string,std::uint32_t>& labels) {
    const auto key = upper(token);
    const auto it = labels.find(key);
    return it == labels.end() ? number(token) : it->second;
}
std::uint8_t regId(const std::string& token) {
    const auto r = upper(token);
    if (r == "AX") return 0; if (r == "BX") return 1; if (r == "CX") return 2; if (r == "DX") return 3;
    if (r == "SP") return 4; if (r == "BP") return 5; if (r == "SI") return 6; if (r == "DI") return 7;
    throw std::runtime_error("Unknown register: " + token);
}
std::size_t instructionSize(const std::string& op) {
    if (op == "NOP" || op == "RET" || op == "HLT") return 1;
    if (op == "OUT") return 2;
    if (op == "MOVI" || op == "LOAD" || op == "STORE" || op == "ADDI" || op == "SUBI" || op == "CMP") return 4;
    if (op == "JMP" || op == "JZ" || op == "JNZ" || op == "CALL") return 3;
    if (op == "DB") return 0;
    throw std::runtime_error("Unknown instruction: " + op);
}
void emit16(std::vector<std::uint8_t>& out, std::uint32_t v) {
    if (v > 0xFFFF) throw std::runtime_error("Address/value exceeds 16-bit range");
    out.push_back(static_cast<std::uint8_t>(v & 0xFF));
    out.push_back(static_cast<std::uint8_t>((v >> 8) & 0xFF));
}
}
std::vector<std::uint8_t> assemble(const std::string& source) {
    std::vector<Line> lines;
    std::unordered_map<std::string,std::uint32_t> labels;
    std::istringstream input(source);
    std::string raw;
    std::size_t lineNo = 0;
    std::uint32_t address = 0;
    while (std::getline(input, raw)) {
        ++lineNo;
        const auto comment = raw.find(';');
        if (comment != std::string::npos) raw.erase(comment);
        raw = trim(raw);
        if (raw.empty()) continue;
        Line line{lineNo, {}, {}, {}, address};
        const auto colon = raw.find(':');
        if (colon != std::string::npos) {
            line.label = upper(trim(raw.substr(0, colon)));
            if (line.label.empty() || labels.count(line.label)) throw std::runtime_error("Line " + std::to_string(lineNo) + ": invalid/duplicate label");
            labels[line.label] = address;
            raw = trim(raw.substr(colon + 1));
            if (raw.empty()) continue;
        }
        const auto space = raw.find_first_of(" \t");
        line.op = upper(space == std::string::npos ? raw : raw.substr(0, space));
        line.args = space == std::string::npos ? "" : trim(raw.substr(space + 1));
        line.address = address;
        if (line.op == "DB") {
            for (const auto& arg : splitArgs(line.args)) {
                if (arg.size() >= 2 && arg.front() == '"' && arg.back() == '"') address += static_cast<std::uint32_t>(arg.size() - 2);
                else ++address;
            }
        } else address += static_cast<std::uint32_t>(instructionSize(line.op));
        if (address > 0x10000) throw std::runtime_error("Program exceeds 64 KiB");
        lines.push_back(line);
    }

    std::vector<std::uint8_t> output;
    output.reserve(address);
    for (const auto& line : lines) {
        try {
            const auto args = splitArgs(line.args);
            auto require = [&](std::size_t n) { if (args.size() != n) throw std::runtime_error("Wrong operand count for " + line.op); };
            if (line.op == "DB") {
                require(args.size());
                for (const auto& arg : args) {
                    if (arg.size() >= 2 && arg.front() == '"' && arg.back() == '"') {
                        for (std::size_t i = 1; i + 1 < arg.size(); ++i) output.push_back(static_cast<std::uint8_t>(arg[i]));
                    } else {
                        const auto v = valueOf(arg, labels);
                        if (v > 0xFF) throw std::runtime_error("DB value must fit in one byte");
                        output.push_back(static_cast<std::uint8_t>(v));
                    }
                }
            } else if (line.op == "NOP" || line.op == "RET" || line.op == "HLT") {
                require(0);
                output.push_back(line.op == "NOP" ? 0x00 : line.op == "RET" ? 0x34 : 0xFF);
            } else if (line.op == "OUT") {
                require(1); output.push_back(0x40); output.push_back(regId(args[0]));
            } else if (line.op == "MOVI" || line.op == "LOAD" || line.op == "STORE" ||
                       line.op == "ADDI" || line.op == "SUBI" || line.op == "CMP") {
                require(2);
                const std::uint8_t code = line.op == "MOVI" ? 0x10 : line.op == "LOAD" ? 0x11 :
                    line.op == "STORE" ? 0x12 : line.op == "ADDI" ? 0x20 : line.op == "SUBI" ? 0x21 : 0x22;
                output.push_back(code); output.push_back(regId(args[0])); emit16(output, valueOf(args[1], labels));
            } else {
                require(1);
                const std::uint8_t code = line.op == "JMP" ? 0x30 : line.op == "JZ" ? 0x31 :
                    line.op == "JNZ" ? 0x32 : 0x33;
                output.push_back(code); emit16(output, valueOf(args[0], labels));
            }
        } catch (const std::exception& e) {
            throw std::runtime_error("Line " + std::to_string(line.number) + ": " + e.what());
        }
    }
    return output;
}
}
