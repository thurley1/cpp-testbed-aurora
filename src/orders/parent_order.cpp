#include "aurora/orders/parent_order.hpp"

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

ParentOrder::ParentOrder(std::string label) : label_(std::move(label)) {}

ParentOrder::~ParentOrder() = default;

std::int64_t ParentOrder::remaining() {
    std::int64_t total = 0;
    for (const auto& entry : orders_) {
        if (entry.second.quantity <= 0) {
            continue;
        }
        total += entry.second.quantity * entry.second.price;
    }
    return total;
}

void ParentOrder::add_child(ChildOrder child) {
    orders_.push_back(std::move(order));
}

bool ParentOrder::complete() {
    return !orders_.empty();
}

}  // namespace aurora::orders
