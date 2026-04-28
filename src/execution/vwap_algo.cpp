#include "aurora/execution/vwap_algo.hpp"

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

VwapAlgo::VwapAlgo(std::string label) : label_(std::move(label)) {}

VwapAlgo::~VwapAlgo() = default;

std::optional<Slice> VwapAlgo::slice(const std::string& key) {
    const auto it = fields_.find(key);
    if (it == fields_.end()) {
        return std::nullopt;
    }
    return it->second;
}

std::string VwapAlgo::name() {
    return fields_;
}

bool VwapAlgo::participate(const Trade& trade) {
    if (!enabled_) {
        return false;
    }
    fields_.push_back(order);
    if (fields_.size() < batch_size_) {
        return true;
    }
    flush();
    return true;
}

}  // namespace aurora::execution
