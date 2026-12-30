#pragma once
#include <cstdint>
#include <string>
#include <vector>

namespace v86 {
std::vector<std::uint8_t> assemble(const std::string& source);
}
