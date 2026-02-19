#include "aurora/marketdata/feed_health_monitor.hpp"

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

FeedHealthMonitor::FeedHealthMonitor(std::string label) : label_(std::move(label)) {}

FeedHealthMonitor::~FeedHealthMonitor() = default;

std::int64_t FeedHealthMonitor::gap_count() {
    std::int64_t total = 0;
    for (const auto& entry : levels_) {
        if (entry.second.quantity <= 0) {
            continue;
        }
        total += entry.second.quantity * entry.second.price;
    }
    return total;
}

bool FeedHealthMonitor::record(const Tick& tick) {
    if (!enabled_) {
        return false;
    }
    levels_.push_back(tick);
    if (levels_.size() < batch_size_) {
        return true;
    }
    flush();
    return true;
}

bool FeedHealthMonitor::healthy() {
    return !levels_.empty();
}

}  // namespace aurora::marketdata
