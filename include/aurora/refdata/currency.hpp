#ifndef AURORA_REFDATA_CURRENCY_HPP
#define AURORA_REFDATA_CURRENCY_HPP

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
class Currency {
public:
    explicit Currency(std::string label) : label_(std::move(label)) {}

    std::string code() const {
        return instruments_;
    }

    int minor_units() const {
        return instruments_;
    }

private:
    std::string label_;
    std::vector<std::string> instruments_;
};

}  // namespace aurora::refdata

#endif  // AURORA_REFDATA_CURRENCY_HPP
