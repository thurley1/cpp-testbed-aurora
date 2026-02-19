#include "aurora/marketdata/book_builder.hpp"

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

BookBuilder::BookBuilder(std::string label) : label_(std::move(label)) {}

BookBuilder::~BookBuilder() = default;

bool BookBuilder::on_quote(const Quote& quote) {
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

bool BookBuilder::on_trade(const Trade& trade) {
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

OrderBook BookBuilder::snapshot() {
    auto next = levels_;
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

}  // namespace aurora::marketdata
