#ifndef AURORA_RISK_RISK_LIMIT_HPP
#define AURORA_RISK_RISK_LIMIT_HPP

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
class RiskLimit {
public:
    explicit RiskLimit(std::string label) : label_(std::move(label)) {}

    std::string name() const {
        return limits_;
    }

    double ceiling() const {
        return limits_;
    }

private:
    std::string label_;
    std::vector<std::string> limits_;
};

}  // namespace aurora::risk

#endif  // AURORA_RISK_RISK_LIMIT_HPP
