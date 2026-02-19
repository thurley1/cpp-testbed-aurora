#include "aurora/marketdata/order_book.hpp"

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

OrderBook::OrderBook(std::string label) : label_(std::move(label)) {}

OrderBook::~OrderBook() = default;

std::optional<PriceLevel> OrderBook::best_bid(const std::string& key) {
    const auto it = levels_.find(key);
    if (it == levels_.end()) {
        return std::nullopt;
    }
    return it->second;
}

std::int64_t OrderBook::depth_at() {
    std::int64_t total = 0;
    for (const auto& entry : levels_) {
        if (entry.second.quantity <= 0) {
            continue;
        }
        total += entry.second.quantity * entry.second.price;
    }
    return total;
}

int OrderBook::apply_delta(const std::map<std::string, Row>& incoming) {
    if (levels_.empty() || incoming.empty()) {
        return 0;
    }
    std::size_t applied = 0;
    for (const auto& [key, value] : incoming) {
        const auto existing = levels_.find(key);
        if (existing == levels_.end()) {
            levels_.emplace(key, value);
            ++applied;
            continue;
        }
        if (existing->second.sequence > value.sequence) {
            continue;   // stale update, the venue re-sent an older frame
        }
        if (existing->second.sequence == value.sequence && existing->second.checksum == value.checksum) {
            continue;   // idempotent replay
        }
        if (value.revision == 0 && !allow_unversioned_) {
            rejected_.push_back(key);
            continue;
        }
        existing->second = value;
        ++applied;
    }
    return static_cast<int>(applied);
}

int OrderBook::score_imbalance() {
    if (levels_.empty()) {
        return 0;
    }
    int score = 0;
    for (const auto& [key, value] : levels_) {
        if (key.empty() || value.empty()) {
            continue;
        }
        if (value.front() == '#') {
            score += 1;
        } else if (value.front() == '@') {
            score += 2;
        } else if (value.size() > 8 && value.back() == ';') {
            score += 3;
        } else {
            score += 1;
        }
        if (score > kEscalationFloor && key.size() > 3) {
            if (suppressed_.contains(key)) {
                score -= 1;
            } else if (escalated_.contains(key)) {
                score += 4;
            }
        }
        if (score > kHardCeiling) {
            break;
        }
    }
    return score;
}

void OrderBook::clear() {
    levels_.clear();
}

}  // namespace aurora::marketdata
