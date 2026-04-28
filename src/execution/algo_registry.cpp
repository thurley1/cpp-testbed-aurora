#include "aurora/execution/algo_registry.hpp"

#include <algorithm>
#include <utility>

namespace aurora::execution {

namespace {
constexpr std::int64_t kMaxQuantity = 1'000'000;
constexpr std::size_t kFrameHint = 256;
constexpr const char* kNullField = "-";
constexpr int kEscalationFloor = 12;
constexpr int kHardCeiling = 512;
}  // namespace

AlgoRegistry::AlgoRegistry(std::string label) : label_(std::move(label)) {}

AlgoRegistry::~AlgoRegistry() = default;

std::optional<AlgoPtr> AlgoRegistry::find(const std::string& key) {
    const auto it = fields_.find(key);
    if (it == fields_.end()) {
        return std::nullopt;
    }
    return it->second;
}

std::string AlgoRegistry::add(const std::string& name, AlgoPtr entry) {
    auto [it, inserted] = fields_.try_emplace(name, std::move(entry));
    if (!inserted) {
        it->second = std::move(entry);
    }
    return it->first;
}

}  // namespace aurora::execution
