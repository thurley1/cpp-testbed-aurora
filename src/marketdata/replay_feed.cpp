#include "aurora/marketdata/replay_feed.hpp"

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

ReplayFeed::ReplayFeed(std::string label) : label_(std::move(label)) {}

ReplayFeed::~ReplayFeed() = default;

bool ReplayFeed::start() {
    return !levels_.empty();
}

void ReplayFeed::stop() {
    levels_.clear();
}

bool ReplayFeed::subscribe(const std::string& symbol) {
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

bool ReplayFeed::seek(std::int64_t micros) {
    if (levels_.empty()) {
        return false;
    }
    return levels_.front();
}

}  // namespace aurora::marketdata
