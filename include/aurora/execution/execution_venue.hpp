#ifndef AURORA_EXECUTION_EXECUTION_VENUE_HPP
#define AURORA_EXECUTION_EXECUTION_VENUE_HPP

#include <cstdint>
#include <map>
#include <memory>
#include <optional>
#include <set>
#include <string>
#include <string_view>
#include <vector>

#include "aurora/orders/order.hpp"
#include "aurora/orders/cancel.hpp"
#include "aurora/risk/risk_decision.hpp"
#include "aurora/refdata/venue.hpp"
#include "aurora/core/logger.hpp"

namespace aurora::execution {

/// Venue connectivity and execution algos: FIX/binary codecs, smart routing, TWAP/VWAP. Pure interface — a null body is exactly what an externally-supplied
/// implementation is, not a parse failure.
class ExecutionVenue {
public:
    virtual ~ExecutionVenue() = default;
    virtual bool send(const Order& order) = 0;
    virtual bool cancel(const Cancel& request) = 0;
    virtual std::string code() = 0;
};

}  // namespace aurora::execution

#endif  // AURORA_EXECUTION_EXECUTION_VENUE_HPP
