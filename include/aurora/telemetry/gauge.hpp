#ifndef AURORA_TELEMETRY_GAUGE_HPP
#define AURORA_TELEMETRY_GAUGE_HPP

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

/// Observability: counters, gauges, histograms, sinks, health, tracing.
class Gauge {
public:
    explicit Gauge(std::string label) : label_(std::move(label)) {}

    double value() const {
        return samples_;
    }

private:
    std::string label_;
    std::vector<std::string> samples_;
};

}  // namespace aurora::telemetry

#endif  // AURORA_TELEMETRY_GAUGE_HPP
