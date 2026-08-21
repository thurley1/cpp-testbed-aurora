#ifndef AURORA_REFDATA_INSTRUMENT_REPOSITORY_HPP
#define AURORA_REFDATA_INSTRUMENT_REPOSITORY_HPP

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

/// Reference data: instruments, venues, currencies, FX rates, trading calendars. Pure interface — a null body is exactly what an externally-supplied
/// implementation is, not a parse failure.
class InstrumentRepository {
public:
    virtual ~InstrumentRepository() = default;
    virtual std::optional<Instrument> find(const std::string& symbol) = 0;
    virtual std::vector<Instrument> all() = 0;
};

}  // namespace aurora::refdata

#endif  // AURORA_REFDATA_INSTRUMENT_REPOSITORY_HPP
