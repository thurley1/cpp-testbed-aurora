#ifndef AURORA_ORDERS_ORDER_STATE_HPP
#define AURORA_ORDERS_ORDER_STATE_HPP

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
enum class OrderState {
    Unknown,
    Active,
    Suspended,
    Retired,
};

}  // namespace aurora::orders

#endif  // AURORA_ORDERS_ORDER_STATE_HPP
