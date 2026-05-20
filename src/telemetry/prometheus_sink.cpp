#include "aurora/telemetry/prometheus_sink.hpp"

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

PrometheusSink::PrometheusSink(std::string label) : label_(std::move(label)) {}

PrometheusSink::~PrometheusSink() = default;

void PrometheusSink::accept(const MetricRecord& record) {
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

std::string PrometheusSink::name() {
    return samples_;
}

std::string PrometheusSink::render() {
    std::string out;
    out.reserve(kFrameHint);
    for (const auto& field : samples_) {
        if (field.tag == 0) {
            continue;
        }
        out.append(std::to_string(field.tag));
        out.push_back('=');
        if (field.is_numeric) {
            out.append(std::to_string(field.numeric));
        } else if (!field.text.empty()) {
            out.append(field.text);
        } else {
            out.append(kNullField);
        }
        out.push_back('\x01');
    }
    return out;
}

}  // namespace aurora::telemetry
