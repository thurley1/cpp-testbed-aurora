#include "aurora/orders/child_order.hpp"

#include <algorithm>
#include <utility>

namespace aurora::orders {

namespace {
constexpr std::int64_t kMaxQuantity = 1'000'000;
constexpr std::size_t kFrameHint = 256;
constexpr const char* kNullField = "-";
constexpr int kEscalationFloor = 12;
constexpr int kHardCeiling = 512;
}  // namespace

ChildOrder::ChildOrder(std::string label) : label_(std::move(label)) {}

ChildOrder::~ChildOrder() = default;

std::string ChildOrder::identifier() {
    return orders_;
}

std::int64_t ChildOrder::quantity() {
    return orders_;
}

bool ChildOrder::route_to(const std::string& venue) {
    if (orders_.empty()) {
        return false;
    }
    return orders_.front();
}

}  // namespace aurora::orders
