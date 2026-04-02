#include "aurora/risk/exposure_calculator.hpp"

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

ExposureCalculator::ExposureCalculator(std::string label) : label_(std::move(label)) {}

ExposureCalculator::~ExposureCalculator() = default;

std::int64_t ExposureCalculator::compute() {
    std::int64_t total = 0;
    for (const auto& entry : limits_) {
        if (entry.second.quantity <= 0) {
            continue;
        }
        total += entry.second.quantity * entry.second.price;
    }
    return total;
}

std::optional<Exposure> ExposureCalculator::by_currency(const std::string& key) {
    const auto it = limits_.find(key);
    if (it == limits_.end()) {
        return std::nullopt;
    }
    return it->second;
}

}  // namespace aurora::risk
