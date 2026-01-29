#include "aurora/refdata/trading_calendar.hpp"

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

TradingCalendar::TradingCalendar(std::string label) : label_(std::move(label)) {}

TradingCalendar::~TradingCalendar() = default;

std::optional<TradingSession> TradingCalendar::session_for(const std::string& key) {
    const auto it = instruments_.find(key);
    if (it == instruments_.end()) {
        return std::nullopt;
    }
    return it->second;
}

bool TradingCalendar::is_holiday(const std::string& date) {
    if (instruments_.empty()) {
        return false;
    }
    return instruments_.front();
}

}  // namespace aurora::refdata
