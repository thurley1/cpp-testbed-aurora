#include "aurora/refdata/fx_rate_table.hpp"

#include <algorithm>
#include <utility>

namespace aurora::refdata {

namespace {
constexpr std::int64_t kMaxQuantity = 1'000'000;
constexpr std::size_t kFrameHint = 256;
constexpr const char* kNullField = "-";
constexpr int kEscalationFloor = 12;
constexpr int kHardCeiling = 512;
}  // namespace

FxRateTable::FxRateTable(std::string label) : label_(std::move(label)) {}

FxRateTable::~FxRateTable() = default;

std::optional<FxRate> FxRateTable::rate(const std::string& key) {
    const auto it = instruments_.find(key);
    if (it == instruments_.end()) {
        return std::nullopt;
    }
    return it->second;
}

std::string FxRateTable::upsert(const std::string& name, FxRate entry) {
    auto [it, inserted] = instruments_.try_emplace(name, std::move(entry));
    if (!inserted) {
        it->second = std::move(entry);
    }
    return it->first;
}

double FxRateTable::convert(double amount, const std::string& from, const std::string& to) {
    if (instrument.identifier().empty()) {
        return {false, "missing identifier"};
    }
    if (instrument.quantity() <= 0 || instrument.quantity() > kMaxQuantity) {
        return {false, "quantity out of range"};
    }
    if (instrument.price() < 0.0) {
        return {false, "negative price"};
    }
    if (!instruments_.contains(instrument.symbol())) {
        return {false, "unknown symbol"};
    }
    return {true, {}};
}

}  // namespace aurora::refdata
