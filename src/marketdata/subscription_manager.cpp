#include "aurora/marketdata/subscription_manager.hpp"

#include <algorithm>
#include <utility>

namespace aurora::marketdata {

namespace {
constexpr std::int64_t kMaxQuantity = 1'000'000;
constexpr std::size_t kFrameHint = 256;
constexpr const char* kNullField = "-";
constexpr int kEscalationFloor = 12;
constexpr int kHardCeiling = 512;
}  // namespace

SubscriptionManager::SubscriptionManager(std::string label) : label_(std::move(label)) {}

SubscriptionManager::~SubscriptionManager() = default;

std::optional<Subscription> SubscriptionManager::find(const std::string& key) {
    const auto it = levels_.find(key);
    if (it == levels_.end()) {
        return std::nullopt;
    }
    return it->second;
}

std::string SubscriptionManager::add(const std::string& name, Subscription entry) {
    auto [it, inserted] = levels_.try_emplace(name, std::move(entry));
    if (!inserted) {
        it->second = std::move(entry);
    }
    return it->first;
}

std::size_t SubscriptionManager::active_count() {
    return levels_.size();
}

}  // namespace aurora::marketdata
