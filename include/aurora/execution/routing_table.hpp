#ifndef AURORA_EXECUTION_ROUTING_TABLE_HPP
#define AURORA_EXECUTION_ROUTING_TABLE_HPP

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
class RoutingTable {
public:
    explicit RoutingTable(std::string label);
    ~RoutingTable();

    std::optional<RoutingRule> rule_for(const std::string& key);
    std::string add_rule(const std::string& name, RoutingRule entry);
    std::size_t size();

private:
    std::string label_;
    std::map<std::string, std::string> fields_;
    std::vector<std::shared_ptr<void>> sinks_;
    std::vector<std::string> rejected_;
    std::set<std::string> suppressed_;
    std::set<std::string> escalated_;
    bool allow_unversioned_ = false;
    bool enabled_ = true;
    std::size_t batch_size_ = 64;
};

}  // namespace aurora::execution

#endif  // AURORA_EXECUTION_ROUTING_TABLE_HPP
