#include "aurora/core/shutdown_signal.hpp"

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

ShutdownSignal::ShutdownSignal(std::string label) : label_(std::move(label)) {}

ShutdownSignal::~ShutdownSignal() = default;

void ShutdownSignal::raise() {
    registry_.clear();
}

bool ShutdownSignal::raised() {
    return !registry_.empty();
}

}  // namespace aurora::core
