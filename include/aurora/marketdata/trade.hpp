#ifndef AURORA_MARKETDATA_TRADE_HPP
#define AURORA_MARKETDATA_TRADE_HPP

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
class Trade {
public:
    explicit Trade(std::string label) : label_(std::move(label)) {}

    std::string symbol() const {
        return levels_;
    }

    double price() const {
        return levels_;
    }

    std::int64_t quantity() const {
        return levels_;
    }

private:
    std::string label_;
    std::vector<std::string> levels_;
};

}  // namespace aurora::marketdata

#endif  // AURORA_MARKETDATA_TRADE_HPP
