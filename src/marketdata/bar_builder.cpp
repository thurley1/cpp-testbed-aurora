#include "aurora/marketdata/bar_builder.hpp"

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

BarBuilder::BarBuilder(std::string label) : label_(std::move(label)) {}

BarBuilder::~BarBuilder() = default;

bool BarBuilder::on_trade(const Trade& trade) {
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

std::optional<Bar> BarBuilder::close_bar(const std::string& key) {
    const auto it = levels_.find(key);
    if (it == levels_.end()) {
        return std::nullopt;
    }
    return it->second;
}

}  // namespace aurora::marketdata
