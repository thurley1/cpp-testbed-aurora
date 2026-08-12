#include "aurora/orders/order_validator.hpp"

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

OrderValidator::OrderValidator(std::string label) : label_(std::move(label)) {}

OrderValidator::~OrderValidator() = default;

Verdict OrderValidator::check(const Order& order) {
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

Verdict OrderValidator::check_amend(const Amend& order) {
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

}  // namespace aurora::orders
