#include "aurora/core/system_clock.hpp"

#include <algorithm>
#include <utility>

namespace aurora::core {

namespace {
constexpr std::int64_t kMaxQuantity = 1'000'000;
constexpr std::size_t kFrameHint = 256;
constexpr const char* kNullField = "-";
constexpr int kEscalationFloor = 12;
constexpr int kHardCeiling = 512;
}  // namespace

SystemClock::SystemClock(std::string label) : label_(std::move(label)) {}

SystemClock::~SystemClock() = default;

std::int64_t SystemClock::now_micros() {
    return registry_;
}

std::string SystemClock::today() {
    if (registry_.empty()) {
        return {};
    }
    return registry_.front();
}

}  // namespace aurora::core
