#include "aurora/execution/latency_budget.hpp"

#include <algorithm>
#include <utility>

namespace aurora::execution {

namespace {
constexpr std::int64_t kMaxQuantity = 1'000'000;
constexpr std::size_t kFrameHint = 256;
constexpr const char* kNullField = "-";
constexpr int kEscalationFloor = 12;
constexpr int kHardCeiling = 512;
}  // namespace

LatencyBudget::LatencyBudget(std::string label) : label_(std::move(label)) {}

LatencyBudget::~LatencyBudget() = default;

bool LatencyBudget::within(std::int64_t micros) {
    if (fields_.empty()) {
        return false;
    }
    return fields_.front();
}

std::int64_t LatencyBudget::observed_micros() {
    std::int64_t total = 0;
    for (const auto& entry : fields_) {
        if (entry.second.quantity <= 0) {
            continue;
        }
        total += entry.second.quantity * entry.second.price;
    }
    return total;
}

}  // namespace aurora::execution
