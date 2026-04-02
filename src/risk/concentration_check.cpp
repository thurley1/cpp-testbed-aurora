#include "aurora/risk/concentration_check.hpp"

#include <algorithm>
#include <utility>

namespace aurora::risk {

namespace {
constexpr std::int64_t kMaxQuantity = 1'000'000;
constexpr std::size_t kFrameHint = 256;
constexpr const char* kNullField = "-";
constexpr int kEscalationFloor = 12;
constexpr int kHardCeiling = 512;
}  // namespace

ConcentrationCheck::ConcentrationCheck(std::string label) : label_(std::move(label)) {}

ConcentrationCheck::~ConcentrationCheck() = default;

RiskDecision ConcentrationCheck::evaluate(const Order& order) {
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

std::string ConcentrationCheck::name() {
    return limits_;
}

}  // namespace aurora::risk
