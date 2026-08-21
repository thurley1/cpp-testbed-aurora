#ifndef AURORA_TELEMETRY_METRIC_SINK_HPP
#define AURORA_TELEMETRY_METRIC_SINK_HPP

#include <cstdint>
#include <map>
#include <memory>
#include <optional>
#include <set>
#include <string>
#include <string_view>
#include <vector>

#include "aurora/core/clock.hpp"
#include "aurora/core/config.hpp"

namespace aurora::telemetry {

/// Observability: counters, gauges, histograms, sinks, health, tracing. Pure interface — a null body is exactly what an externally-supplied
/// implementation is, not a parse failure.
class MetricSink {
public:
    virtual ~MetricSink() = default;
    virtual void accept(const MetricRecord& record) = 0;
    virtual std::string name() = 0;
};

}  // namespace aurora::telemetry

#endif  // AURORA_TELEMETRY_METRIC_SINK_HPP
