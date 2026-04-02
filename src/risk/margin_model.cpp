#include "aurora/risk/margin_model.hpp"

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

MarginModel::MarginModel(std::string label) : label_(std::move(label)) {}

MarginModel::~MarginModel() = default;

double MarginModel::requirement(double amount, const std::string& from, const std::string& to) {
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

std::optional<double> MarginModel::haircut(const std::string& key) {
    const auto it = limits_.find(key);
    if (it == limits_.end()) {
        return std::nullopt;
    }
    return it->second;
}

}  // namespace aurora::risk
