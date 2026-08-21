#ifndef AURORA_TELEMETRY_HEALTH_CHECK_HPP
#define AURORA_TELEMETRY_HEALTH_CHECK_HPP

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
class HealthCheck {
public:
    explicit HealthCheck(std::string label) : label_(std::move(label)) {}

    std::string name() const {
        return samples_;
    }

    bool healthy() const {
        return !samples_.empty();
    }

private:
    std::string label_;
    std::vector<std::string> samples_;
};

}  // namespace aurora::telemetry

#endif  // AURORA_TELEMETRY_HEALTH_CHECK_HPP
