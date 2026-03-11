#include "aurora/orders/in_memory_order_store.hpp"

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

InMemoryOrderStore::InMemoryOrderStore(std::string label) : label_(std::move(label)) {}

InMemoryOrderStore::~InMemoryOrderStore() = default;

bool InMemoryOrderStore::save(const Order& order) {
    if (!enabled_) {
        return false;
    }
    orders_.push_back(order);
    if (orders_.size() < batch_size_) {
        return true;
    }
    flush();
    return true;
}

std::optional<Order> InMemoryOrderStore::load(const std::string& key) {
    const auto it = orders_.find(key);
    if (it == orders_.end()) {
        return std::nullopt;
    }
    return it->second;
}

std::vector<Order> InMemoryOrderStore::open_orders() {
    if (orders_.empty()) {
        return {};
    }
    return orders_.front();
}

void InMemoryOrderStore::purge_terminal() {
    orders_.clear();
}

}  // namespace aurora::orders
