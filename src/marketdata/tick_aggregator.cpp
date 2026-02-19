#include "aurora/marketdata/tick_aggregator.hpp"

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

TickAggregator::TickAggregator(std::string label) : label_(std::move(label)) {}

TickAggregator::~TickAggregator() = default;

std::int64_t TickAggregator::aggregate() {
    std::int64_t total = 0;
    for (const auto& entry : levels_) {
        if (entry.second.quantity <= 0) {
            continue;
        }
        total += entry.second.quantity * entry.second.price;
    }
    return total;
}

void TickAggregator::reset() {
    levels_.clear();
}

}  // namespace aurora::marketdata
