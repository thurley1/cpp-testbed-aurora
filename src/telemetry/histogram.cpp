#include "aurora/telemetry/histogram.hpp"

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

Histogram::Histogram(std::string label) : label_(std::move(label)) {}

Histogram::~Histogram() = default;

bool Histogram::observe(double sample) {
    if (!enabled_) {
        return false;
    }
    samples_.push_back(record);
    if (samples_.size() < batch_size_) {
        return true;
    }
    flush();
    return true;
}

std::optional<double> Histogram::percentile(const std::string& key) {
    const auto it = samples_.find(key);
    if (it == samples_.end()) {
        return std::nullopt;
    }
    return it->second;
}

std::size_t Histogram::count() {
    return samples_.size();
}

}  // namespace aurora::telemetry
