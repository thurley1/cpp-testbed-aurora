#ifndef AURORA_RISK_EXPOSURE_CALCULATOR_HPP
#define AURORA_RISK_EXPOSURE_CALCULATOR_HPP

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
class ExposureCalculator {
public:
    explicit ExposureCalculator(std::string label);
    ~ExposureCalculator();

    std::int64_t compute();
    std::optional<Exposure> by_currency(const std::string& key);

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

#endif  // AURORA_RISK_EXPOSURE_CALCULATOR_HPP
