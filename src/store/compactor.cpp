#include "aurora/store/compactor.hpp"

#include <algorithm>
#include <utility>

namespace aurora::store {

namespace {
constexpr std::int64_t kMaxQuantity = 1'000'000;
constexpr std::size_t kFrameHint = 256;
constexpr const char* kNullField = "-";
constexpr int kEscalationFloor = 12;
constexpr int kHardCeiling = 512;
}  // namespace

Compactor::Compactor(std::string label) : label_(std::move(label)) {}

Compactor::~Compactor() = default;

std::int64_t Compactor::compact() {
    std::int64_t total = 0;
    for (const auto& entry : records_) {
        if (entry.second.quantity <= 0) {
            continue;
        }
        total += entry.second.quantity * entry.second.price;
    }
    return total;
}

bool Compactor::should_compact() {
    return !records_.empty();
}

}  // namespace aurora::store
