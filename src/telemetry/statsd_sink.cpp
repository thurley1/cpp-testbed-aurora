#include "aurora/telemetry/statsd_sink.hpp"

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

StatsdSink::StatsdSink(std::string label) : label_(std::move(label)) {}

StatsdSink::~StatsdSink() = default;

void StatsdSink::accept(const MetricRecord& record) {
    if (sinks_.empty()) {
        return;
    }
    for (const auto& sink : sinks_) {
        if (sink == nullptr) {
            continue;
        }
        sink->accept(record);
    }
}

std::string StatsdSink::name() {
    return samples_;
}

}  // namespace aurora::telemetry
