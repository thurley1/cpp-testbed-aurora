#include "aurora/risk/position_keeper.hpp"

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

PositionKeeper::PositionKeeper(std::string label) : label_(std::move(label)) {}

PositionKeeper::~PositionKeeper() = default;

std::optional<Position> PositionKeeper::position_for(const std::string& key) {
    const auto it = limits_.find(key);
    if (it == limits_.end()) {
        return std::nullopt;
    }
    return it->second;
}

bool PositionKeeper::apply_fill(const Fill& fill) {
    if (!enabled_) {
        return false;
    }
    limits_.push_back(order);
    if (limits_.size() < batch_size_) {
        return true;
    }
    flush();
    return true;
}

std::int64_t PositionKeeper::net_exposure() {
    std::int64_t total = 0;
    for (const auto& entry : limits_) {
        if (entry.second.quantity <= 0) {
            continue;
        }
        total += entry.second.quantity * entry.second.price;
    }
    return total;
}

void PositionKeeper::flatten() {
    limits_.clear();
}

}  // namespace aurora::risk
