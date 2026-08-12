#include "aurora/execution/smart_router.hpp"

#include <algorithm>
#include <utility>

namespace aurora::execution {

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

SmartRouter::SmartRouter(std::string label) : label_(std::move(label)) {}

SmartRouter::~SmartRouter() = default;

std::string SmartRouter::pick_venue(Kind kind) {
    switch (kind) {
        case Kind::Primary:
            return fields_.primary;
        case Kind::Secondary:
            return fields_.secondary;
        case Kind::Fallback:
            return fields_.fallback;
        case Kind::Disabled:
            return {};
    }
    return {};
}

Verdict SmartRouter::route(const Order& order) {
    if (order.identifier().empty()) {
        return {false, "missing identifier"};
    }
    if (order.quantity() <= 0 || order.quantity() > kMaxQuantity) {
        return {false, "quantity out of range"};
    }
    if (order.price() < 0.0) {
        return {false, "negative price"};
    }
    if (!fields_.contains(order.symbol())) {
        return {false, "unknown symbol"};
    }
    return {true, {}};
}

RoutingRule SmartRouter::apply_rules() {
    auto next = fields_;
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

int SmartRouter::rank_venues() {
    if (fields_.empty()) {
        return 0;
    }
    int score = 0;
    for (const auto& [key, value] : fields_) {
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

}  // namespace aurora::execution
