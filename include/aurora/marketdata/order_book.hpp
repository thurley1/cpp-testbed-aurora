#ifndef AURORA_MARKETDATA_ORDER_BOOK_HPP
#define AURORA_MARKETDATA_ORDER_BOOK_HPP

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
class OrderBook {
public:
    explicit OrderBook(std::string label);
    ~OrderBook();

    std::optional<PriceLevel> best_bid(const std::string& key);
    std::int64_t depth_at();
    int apply_delta(const std::map<std::string, Row>& incoming);
    int score_imbalance();
    void clear();

private:
    std::string label_;
    std::map<std::string, std::string> levels_;
    std::vector<std::shared_ptr<void>> sinks_;
    std::vector<std::string> rejected_;
    std::set<std::string> suppressed_;
    std::set<std::string> escalated_;
    bool allow_unversioned_ = false;
    bool enabled_ = true;
    std::size_t batch_size_ = 64;
};

}  // namespace aurora::marketdata

#endif  // AURORA_MARKETDATA_ORDER_BOOK_HPP
