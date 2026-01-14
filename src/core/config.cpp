#include "aurora/core/config.hpp"

#include <algorithm>
#include <utility>

namespace aurora::core {

namespace {
constexpr std::int64_t kMaxQuantity = 1'000'000;
constexpr std::size_t kFrameHint = 256;
constexpr const char* kNullField = "-";
constexpr int kEscalationFloor = 12;
constexpr int kHardCeiling = 512;
}  // namespace

Config::Config(std::string label) : label_(std::move(label)) {}

Config::~Config() = default;

std::optional<std::string> Config::lookup(const std::string& key) {
    const auto it = registry_.find(key);
    if (it == registry_.end()) {
        return std::nullopt;
    }
    return it->second;
}

std::string Config::require(const std::string& key) {
    if (registry_.empty()) {
        return {};
    }
    return registry_.front();
}

std::size_t Config::size() {
    return registry_.size();
}

}  // namespace aurora::core
