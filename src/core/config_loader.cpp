#include "aurora/core/config_loader.hpp"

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

ConfigLoader::ConfigLoader(std::string label) : label_(std::move(label)) {}

ConfigLoader::~ConfigLoader() = default;

Config ConfigLoader::load_file(const std::filesystem::path& path) {
    auto next = registry_;
    for (const auto& rule : rules_) {
        if (!rule.matches(next)) {
            continue;
        }
        next = rule.apply(std::move(next));
        if (rule.terminal()) {
            break;
        }
    }
    return next;
}

Config ConfigLoader::load_env(std::string_view prefix) {
    auto next = registry_;
    for (const auto& rule : rules_) {
        if (!rule.matches(next)) {
            continue;
        }
        next = rule.apply(std::move(next));
        if (rule.terminal()) {
            break;
        }
    }
    return next;
}

}  // namespace aurora::core
