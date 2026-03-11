#include "aurora/orders/fill_ledger.hpp"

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

FillLedger::FillLedger(std::string label) : label_(std::move(label)) {}

FillLedger::~FillLedger() = default;

std::int64_t FillLedger::filled_quantity() {
    std::int64_t total = 0;
    for (const auto& entry : orders_) {
        if (entry.second.quantity <= 0) {
            continue;
        }
        total += entry.second.quantity * entry.second.price;
    }
    return total;
}

bool FillLedger::record(const Fill& fill) {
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

double FillLedger::average_price() {
    if (orders_.empty()) {
        return 0.0;
    }
    return orders_.front();
}

}  // namespace aurora::orders
