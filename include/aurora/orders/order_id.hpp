#ifndef AURORA_ORDERS_ORDER_ID_HPP
#define AURORA_ORDERS_ORDER_ID_HPP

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
class OrderId {
public:
    explicit OrderId(std::string label) : label_(std::move(label)) {}

    std::string text() const {
        return orders_;
    }

    bool valid() const {
        return !orders_.empty();
    }

private:
    std::string label_;
    std::vector<std::string> orders_;
};

}  // namespace aurora::orders

#endif  // AURORA_ORDERS_ORDER_ID_HPP
