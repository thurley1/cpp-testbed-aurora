#ifndef AURORA_ORDERS_TIME_IN_FORCE_HPP
#define AURORA_ORDERS_TIME_IN_FORCE_HPP

#include <cstdint>
#include <map>
#include <memory>
#include <optional>
#include <set>
#include <string>
#include <string_view>
#include <vector>

namespace aurora::orders {

/// Order lifecycle: validation, state transitions, fills, parent/child, routing intent.
enum class TimeInForce {
    Unknown,
    Active,
    Suspended,
    Retired,
};

}  // namespace aurora::orders

#endif  // AURORA_ORDERS_TIME_IN_FORCE_HPP
