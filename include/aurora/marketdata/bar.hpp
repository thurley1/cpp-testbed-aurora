#ifndef AURORA_MARKETDATA_BAR_HPP
#define AURORA_MARKETDATA_BAR_HPP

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
class Bar {
public:
    explicit Bar(std::string label) : label_(std::move(label)) {}

    double open() const {
        return levels_;
    }

    double close() const {
        return levels_;
    }

    std::int64_t volume() const {
        return levels_;
    }

private:
    std::string label_;
    std::vector<std::string> levels_;
};

}  // namespace aurora::marketdata

#endif  // AURORA_MARKETDATA_BAR_HPP
