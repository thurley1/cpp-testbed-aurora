#ifndef AURORA_REFDATA_INSTRUMENT_KIND_HPP
#define AURORA_REFDATA_INSTRUMENT_KIND_HPP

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
enum class InstrumentKind {
    Unknown,
    Active,
    Suspended,
    Retired,
};

}  // namespace aurora::refdata

#endif  // AURORA_REFDATA_INSTRUMENT_KIND_HPP
