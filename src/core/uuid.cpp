#include "aurora/core/uuid.hpp"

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

Uuid::Uuid(std::string label) : label_(std::move(label)) {}

Uuid::~Uuid() = default;

std::string Uuid::text() {
    return registry_;
}

bool Uuid::valid() {
    return !registry_.empty();
}

}  // namespace aurora::core
