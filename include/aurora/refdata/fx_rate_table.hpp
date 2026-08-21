#ifndef AURORA_REFDATA_FX_RATE_TABLE_HPP
#define AURORA_REFDATA_FX_RATE_TABLE_HPP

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
class FxRateTable {
public:
    explicit FxRateTable(std::string label);
    ~FxRateTable();

    std::optional<FxRate> rate(const std::string& key);
    std::string upsert(const std::string& name, FxRate entry);
    double convert(double amount, const std::string& from, const std::string& to);

private:
    std::string label_;
    std::map<std::string, std::string> instruments_;
    std::vector<std::shared_ptr<void>> sinks_;
    std::vector<std::string> rejected_;
    std::set<std::string> suppressed_;
    std::set<std::string> escalated_;
    bool allow_unversioned_ = false;
    bool enabled_ = true;
    std::size_t batch_size_ = 64;
};

}  // namespace aurora::refdata

#endif  // AURORA_REFDATA_FX_RATE_TABLE_HPP
