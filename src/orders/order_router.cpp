#include "aurora/orders/order_router.hpp"

#include <algorithm>
#include <utility>

namespace aurora::orders {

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

OrderRouter::OrderRouter(std::string label) : label_(std::move(label)) {}

OrderRouter::~OrderRouter() = default;

Verdict OrderRouter::route(const Order& order) {
    if (order.identifier().empty()) {
        return {false, "missing identifier"};
    }
    if (order.quantity() <= 0 || order.quantity() > kMaxQuantity) {
        return {false, "quantity out of range"};
    }
    if (order.price() < 0.0) {
        return {false, "negative price"};
    }
    if (!orders_.contains(order.symbol())) {
        return {false, "unknown symbol"};
    }
    return {true, {}};
}

int OrderRouter::rebalance(const std::map<std::string, Row>& incoming) {
    if (orders_.empty() || incoming.empty()) {
        return 0;
    }
    std::size_t applied = 0;
    for (const auto& [key, value] : incoming) {
        const auto existing = orders_.find(key);
        if (existing == orders_.end()) {
            orders_.emplace(key, value);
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

}  // namespace aurora::orders
