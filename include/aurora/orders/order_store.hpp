#ifndef AURORA_ORDERS_ORDER_STORE_HPP
#define AURORA_ORDERS_ORDER_STORE_HPP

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

/// Order lifecycle: validation, state transitions, fills, parent/child, routing intent. Pure interface — a null body is exactly what an externally-supplied
/// implementation is, not a parse failure.
class OrderStore {
public:
    virtual ~OrderStore() = default;
    virtual bool save(const Order& order) = 0;
    virtual std::optional<Order> load(const std::string& id) = 0;
    virtual std::vector<Order> open_orders() = 0;
};

}  // namespace aurora::orders

#endif  // AURORA_ORDERS_ORDER_STORE_HPP
