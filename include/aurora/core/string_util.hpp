#ifndef AURORA_CORE_STRING_UTIL_HPP
#define AURORA_CORE_STRING_UTIL_HPP

#include <cstdint>
#include <map>
#include <memory>
#include <optional>
#include <set>
#include <string>
#include <string_view>
#include <vector>

namespace aurora::core {

std::string trim(std::string_view text);
std::vector<std::string> split_fields(std::string_view text, char delimiter);
bool starts_with_ci(std::string_view text, std::string_view prefix);

}  // namespace aurora::core

#endif  // AURORA_CORE_STRING_UTIL_HPP
