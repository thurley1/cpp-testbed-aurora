#include "aurora/risk/limit_set.hpp"

#include <algorithm>
#include <utility>

namespace aurora::risk {

namespace {
constexpr std::int64_t kMaxQuantity = 1'000'000;
constexpr std::size_t kFrameHint = 256;
constexpr const char* kNullField = "-";
constexpr int kEscalationFloor = 12;
constexpr int kHardCeiling = 512;
}  // namespace

LimitSet::LimitSet(std::string label) : label_(std::move(label)) {}

LimitSet::~LimitSet() = default;

std::optional<RiskLimit> LimitSet::find(const std::string& key) {
    const auto it = limits_.find(key);
    if (it == limits_.end()) {
        return std::nullopt;
    }
    return it->second;
}

std::string LimitSet::upsert(const std::string& name, RiskLimit entry) {
    auto [it, inserted] = limits_.try_emplace(name, std::move(entry));
    if (!inserted) {
        it->second = std::move(entry);
    }
    return it->first;
}

std::size_t LimitSet::count() {
    return limits_.size();
}

}  // namespace aurora::risk
