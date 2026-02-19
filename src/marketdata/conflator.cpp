#include "aurora/marketdata/conflator.hpp"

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

Conflator::Conflator(std::string label) : label_(std::move(label)) {}

Conflator::~Conflator() = default;

bool Conflator::offer(const Quote& quote) {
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

std::vector<Quote> Conflator::drain() {
    if (levels_.empty()) {
        return {};
    }
    return levels_.front();
}

}  // namespace aurora::marketdata
