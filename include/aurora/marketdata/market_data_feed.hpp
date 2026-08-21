#ifndef AURORA_MARKETDATA_MARKET_DATA_FEED_HPP
#define AURORA_MARKETDATA_MARKET_DATA_FEED_HPP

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

/// Market data ingest: feeds, books, conflation, bar building, feed health. Pure interface — a null body is exactly what an externally-supplied
/// implementation is, not a parse failure.
class MarketDataFeed {
public:
    virtual ~MarketDataFeed() = default;
    virtual bool start() = 0;
    virtual void stop() = 0;
    virtual bool subscribe(const std::string& symbol) = 0;
};

}  // namespace aurora::marketdata

#endif  // AURORA_MARKETDATA_MARKET_DATA_FEED_HPP
