#include "aurora/telemetry/metric_registry.hpp"

#include <algorithm>
#include <utility>

namespace aurora::telemetry {

namespace {
constexpr std::int64_t kMaxQuantity = 1'000'000;
constexpr std::size_t kFrameHint = 256;
constexpr const char* kNullField = "-";
constexpr int kEscalationFloor = 12;
constexpr int kHardCeiling = 512;
}  // namespace

MetricRegistry::MetricRegistry(std::string label) : label_(std::move(label)) {}

MetricRegistry::~MetricRegistry() = default;

std::optional<Counter> MetricRegistry::counter(const std::string& key) {
    const auto it = samples_.find(key);
    if (it == samples_.end()) {
        return std::nullopt;
    }
    return it->second;
}

std::string MetricRegistry::register_metric(const std::string& name, MetricRecord entry) {
    auto [it, inserted] = samples_.try_emplace(name, std::move(entry));
    if (!inserted) {
        it->second = std::move(entry);
    }
    return it->first;
}

std::size_t MetricRegistry::size() {
    return samples_.size();
}

}  // namespace aurora::telemetry
