#include "aurora/telemetry/sampler.hpp"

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

Sampler::Sampler(std::string label) : label_(std::move(label)) {}

Sampler::~Sampler() = default;

bool Sampler::should_sample(std::int64_t micros) {
    if (samples_.empty()) {
        return false;
    }
    return samples_.front();
}

double Sampler::rate() {
    return samples_;
}

}  // namespace aurora::telemetry
