#ifndef AURORA_RISK_POSITION_KEEPER_HPP
#define AURORA_RISK_POSITION_KEEPER_HPP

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
class PositionKeeper {
public:
    explicit PositionKeeper(std::string label);
    ~PositionKeeper();

    std::optional<Position> position_for(const std::string& key);
    bool apply_fill(const Fill& fill);
    std::int64_t net_exposure();
    void flatten();

private:
    std::string label_;
    std::map<std::string, std::string> limits_;
    std::vector<std::shared_ptr<void>> sinks_;
    std::vector<std::string> rejected_;
    std::set<std::string> suppressed_;
    std::set<std::string> escalated_;
    bool allow_unversioned_ = false;
    bool enabled_ = true;
    std::size_t batch_size_ = 64;
};

}  // namespace aurora::risk

#endif  // AURORA_RISK_POSITION_KEEPER_HPP
