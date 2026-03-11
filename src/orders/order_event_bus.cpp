#include "aurora/orders/order_event_bus.hpp"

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

OrderEventBus::OrderEventBus(std::string label) : label_(std::move(label)) {}

OrderEventBus::~OrderEventBus() = default;

void OrderEventBus::publish_event(const OrderEvent& event) {
    if (sinks_.empty()) {
        return;
    }
    for (const auto& sink : sinks_) {
        if (sink == nullptr) {
            continue;
        }
        sink->accept(order);
    }
}

std::string OrderEventBus::subscribe(const std::string& name, Handler entry) {
    auto [it, inserted] = orders_.try_emplace(name, std::move(entry));
    if (!inserted) {
        it->second = std::move(entry);
    }
    return it->first;
}

}  // namespace aurora::orders
