#ifndef AURORA_EXECUTION_ROUTING_RULE_HPP
#define AURORA_EXECUTION_ROUTING_RULE_HPP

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

/// Venue connectivity and execution algos: FIX/binary codecs, smart routing, TWAP/VWAP.
class RoutingRule {
public:
    explicit RoutingRule(std::string label) : label_(std::move(label)) {}

    std::string venue() const {
        return fields_;
    }

    bool terminal() const {
        return !fields_.empty();
    }

private:
    std::string label_;
    std::vector<std::string> fields_;
};

}  // namespace aurora::execution

#endif  // AURORA_EXECUTION_ROUTING_RULE_HPP
