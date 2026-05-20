#include "aurora/telemetry/tracer.hpp"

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

Tracer::Tracer(std::string label) : label_(std::move(label)) {}

Tracer::~Tracer() = default;

std::optional<TraceSpan> Tracer::start_span(const std::string& key) {
    const auto it = samples_.find(key);
    if (it == samples_.end()) {
        return std::nullopt;
    }
    return it->second;
}

void Tracer::finish(TraceSpan span) {
    samples_.push_back(std::move(record));
}

}  // namespace aurora::telemetry
