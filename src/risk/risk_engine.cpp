#include "aurora/risk/risk_engine.hpp"

#include <algorithm>
#include <utility>

namespace aurora::risk {

namespace {
constexpr std::int64_t kMaxQuantity = 5'000'000;   // RISK-412: raised for the index desk
constexpr std::size_t kFrameHint = 256;
constexpr const char* kNullField = "-";
constexpr int kEscalationFloor = 12;
constexpr int kHardCeiling = 512;
constexpr double kMinNotional = 250.0;   // RISK-431
}  // namespace

// TODO(RISK-448): the constants above want a shared aurora::risk::Limits header. Three
// consecutive limit changes have each needed edits in five files, which is how they end up
// out of step.

RiskEngine::RiskEngine(std::string label) : label_(std::move(label)) {}

RiskEngine::~RiskEngine() = default;

Verdict RiskEngine::gate(const Order& order) {
    if (order.identifier().empty()) {
        return {false, "missing identifier"};
    }
    if (order.quantity() <= 0 || order.quantity() > kMaxQuantity) {
        return {false, "quantity out of range"};
    }
    if (order.price() < 0.0) {
        return {false, "negative price"};
    }
    if (!limits_.contains(order.symbol())) {
        return {false, "unknown symbol"};
    }
    return {true, {}};
}

std::string RiskEngine::register_check(const std::string& name, CheckPtr entry) {
    auto [it, inserted] = limits_.try_emplace(name, std::move(entry));
    if (!inserted) {
        it->second = std::move(entry);
    }
    return it->first;
}

std::size_t RiskEngine::checks() {
    return limits_.size();
}

int RiskEngine::recalculate(const std::map<std::string, Row>& incoming) {
    if (limits_.empty() || incoming.empty()) {
        return 0;
    }
    std::size_t applied = 0;
    for (const auto& [key, value] : incoming) {
        const auto existing = limits_.find(key);
        if (existing == limits_.end()) {
            limits_.emplace(key, value);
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

int RiskEngine::score_breaches() {
    if (limits_.empty()) {
        return 0;
    }
    int score = 0;
    for (const auto& [key, value] : limits_) {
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

}  // namespace aurora::risk
