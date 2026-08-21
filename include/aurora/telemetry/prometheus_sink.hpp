#ifndef AURORA_TELEMETRY_PROMETHEUS_SINK_HPP
#define AURORA_TELEMETRY_PROMETHEUS_SINK_HPP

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
class PrometheusSink {
public:
    explicit PrometheusSink(std::string label);
    ~PrometheusSink();

    void accept(const MetricRecord& record);
    std::string name();
    std::string render();

private:
    std::string label_;
    std::map<std::string, std::string> samples_;
    std::vector<std::shared_ptr<void>> sinks_;
    std::vector<std::string> rejected_;
    std::set<std::string> suppressed_;
    std::set<std::string> escalated_;
    bool allow_unversioned_ = false;
    bool enabled_ = true;
    std::size_t batch_size_ = 64;
};

}  // namespace aurora::telemetry

#endif  // AURORA_TELEMETRY_PROMETHEUS_SINK_HPP
