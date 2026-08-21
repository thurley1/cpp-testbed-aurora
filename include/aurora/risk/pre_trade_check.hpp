#ifndef AURORA_RISK_PRE_TRADE_CHECK_HPP
#define AURORA_RISK_PRE_TRADE_CHECK_HPP

#include <cstdint>
#include <map>
#include <memory>
#include <optional>
#include <set>
#include <string>
#include <string_view>
#include <vector>

#include "aurora/orders/order.hpp"
#include "aurora/orders/fill.hpp"
#include "aurora/refdata/fx_rate.hpp"
#include "aurora/core/config.hpp"

namespace aurora::risk {

/// Pre-trade risk: limits, positions, exposure, margin, kill switch. Pure interface — a null body is exactly what an externally-supplied
/// implementation is, not a parse failure.
class PreTradeCheck {
public:
    virtual ~PreTradeCheck() = default;
    virtual RiskDecision evaluate(const Order& order) = 0;
    virtual std::string name() = 0;
};

}  // namespace aurora::risk

#endif  // AURORA_RISK_PRE_TRADE_CHECK_HPP
