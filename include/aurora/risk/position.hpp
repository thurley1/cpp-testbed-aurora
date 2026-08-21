#ifndef AURORA_RISK_POSITION_HPP
#define AURORA_RISK_POSITION_HPP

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

/// Pre-trade risk: limits, positions, exposure, margin, kill switch.
class Position {
public:
    explicit Position(std::string label) : label_(std::move(label)) {}

    std::string symbol() const {
        return limits_;
    }

    std::int64_t net_quantity() const {
        return limits_;
    }

private:
    std::string label_;
    std::vector<std::string> limits_;
};

}  // namespace aurora::risk

#endif  // AURORA_RISK_POSITION_HPP
