#ifndef AURORA_ORDERS_ORDER_EVENT_HPP
#define AURORA_ORDERS_ORDER_EVENT_HPP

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
class OrderEvent {
public:
    explicit OrderEvent(std::string label) : label_(std::move(label)) {}

    std::string kind() const {
        return orders_;
    }

    std::uint32_t sequence() const {
        return orders_;
    }

private:
    std::string label_;
    std::vector<std::string> orders_;
};

}  // namespace aurora::orders

#endif  // AURORA_ORDERS_ORDER_EVENT_HPP
