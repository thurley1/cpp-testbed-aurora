#ifndef AURORA_ORDERS_ORDER_VALIDATOR_HPP
#define AURORA_ORDERS_ORDER_VALIDATOR_HPP

#include <cstdint>
#include <map>
#include <memory>
#include <optional>
#include <set>
#include <string>
#include <string_view>
#include <vector>

#include "aurora/core/uuid.hpp"
#include "aurora/refdata/instrument.hpp"
#include "aurora/marketdata/quote.hpp"

namespace aurora::orders {

/// Order lifecycle: validation, state transitions, fills, parent/child, routing intent.
class OrderValidator {
public:
    explicit OrderValidator(std::string label);
    ~OrderValidator();

    Verdict check(const Order& order);
    Verdict check_amend(const Amend& order);

private:
    std::string label_;
    std::map<std::string, std::string> orders_;
    std::vector<std::shared_ptr<void>> sinks_;
    std::vector<std::string> rejected_;
    std::set<std::string> suppressed_;
    std::set<std::string> escalated_;
    bool allow_unversioned_ = false;
    bool enabled_ = true;
    std::size_t batch_size_ = 64;
};

}  // namespace aurora::orders

#endif  // AURORA_ORDERS_ORDER_VALIDATOR_HPP
