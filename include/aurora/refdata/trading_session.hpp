#ifndef AURORA_REFDATA_TRADING_SESSION_HPP
#define AURORA_REFDATA_TRADING_SESSION_HPP

#include <cstdint>
#include <map>
#include <memory>
#include <optional>
#include <set>
#include <string>
#include <string_view>
#include <vector>

#include "aurora/core/config.hpp"
#include "aurora/core/clock.hpp"

namespace aurora::refdata {

/// Reference data: instruments, venues, currencies, FX rates, trading calendars.
class TradingSession {
public:
    explicit TradingSession(std::string label) : label_(std::move(label)) {}

    std::string name() const {
        return instruments_;
    }

    bool open() const {
        return !instruments_.empty();
    }

private:
    std::string label_;
    std::vector<std::string> instruments_;
};

}  // namespace aurora::refdata

#endif  // AURORA_REFDATA_TRADING_SESSION_HPP
