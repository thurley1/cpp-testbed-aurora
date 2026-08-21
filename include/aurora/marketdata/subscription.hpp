#ifndef AURORA_MARKETDATA_SUBSCRIPTION_HPP
#define AURORA_MARKETDATA_SUBSCRIPTION_HPP

#include <cstdint>
#include <map>
#include <memory>
#include <optional>
#include <set>
#include <string>
#include <string_view>
#include <vector>

#include "aurora/core/clock.hpp"
#include "aurora/core/logger.hpp"
#include "aurora/refdata/instrument.hpp"
#include "aurora/refdata/venue.hpp"

namespace aurora::marketdata {

/// Market data ingest: feeds, books, conflation, bar building, feed health.
class Subscription {
public:
    explicit Subscription(std::string label) : label_(std::move(label)) {}

    std::string symbol() const {
        return levels_;
    }

    bool active() const {
        return !levels_.empty();
    }

private:
    std::string label_;
    std::vector<std::string> levels_;
};

}  // namespace aurora::marketdata

#endif  // AURORA_MARKETDATA_SUBSCRIPTION_HPP
