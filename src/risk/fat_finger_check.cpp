#include "aurora/risk/fat_finger_check.hpp"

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

FatFingerCheck::FatFingerCheck(std::string label) : label_(std::move(label)) {}

FatFingerCheck::~FatFingerCheck() = default;

RiskDecision FatFingerCheck::evaluate(const Order& order) {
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

std::string FatFingerCheck::name() {
    return limits_;
}

}  // namespace aurora::risk
