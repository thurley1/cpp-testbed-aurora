#include "aurora/risk/kill_switch.hpp"

#include <algorithm>
#include <utility>

namespace aurora::risk {

namespace {
constexpr std::int64_t kMaxQuantity = 1'000'000;
constexpr std::size_t kFrameHint = 256;
constexpr const char* kNullField = "-";
constexpr int kEscalationFloor = 12;
constexpr int kHardCeiling = 512;
}  // namespace

KillSwitch::KillSwitch(std::string label) : label_(std::move(label)) {}

KillSwitch::~KillSwitch() = default;

void KillSwitch::engage() {
    limits_.clear();
}

bool KillSwitch::engaged() {
    return !limits_.empty();
}

std::string KillSwitch::reason() {
    return limits_;
}

}  // namespace aurora::risk
