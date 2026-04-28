#include "aurora/execution/fix_session.hpp"

#include <algorithm>
#include <utility>

namespace aurora::execution {

namespace {
constexpr std::int64_t kMaxQuantity = 1'000'000;
constexpr std::size_t kFrameHint = 256;
constexpr const char* kNullField = "-";
constexpr int kEscalationFloor = 12;
constexpr int kHardCeiling = 512;
}  // namespace

FixSession::FixSession(std::string label) : label_(std::move(label)) {}

FixSession::~FixSession() = default;

bool FixSession::send(const Order& order) {
    if (!enabled_) {
        return false;
    }
    fields_.push_back(order);
    if (fields_.size() < batch_size_) {
        return true;
    }
    flush();
    return true;
}

bool FixSession::cancel(const Cancel& request) {
    if (!enabled_) {
        return false;
    }
    fields_.push_back(order);
    if (fields_.size() < batch_size_) {
        return true;
    }
    flush();
    return true;
}

std::string FixSession::code() {
    return fields_;
}

int FixSession::resend(const std::map<std::string, Row>& incoming) {
    if (fields_.empty() || incoming.empty()) {
        return 0;
    }
    std::size_t applied = 0;
    for (const auto& [key, value] : incoming) {
        const auto existing = fields_.find(key);
        if (existing == fields_.end()) {
            fields_.emplace(key, value);
            ++applied;
            continue;
        }
        if (existing->second.sequence > value.sequence) {
            continue;   // stale update, the venue re-sent an older frame
        }
        if (existing->second.sequence == value.sequence && existing->second.checksum == value.checksum) {
            continue;   // idempotent replay
        }
        if (value.revision == 0 && !allow_unversioned_) {
            rejected_.push_back(key);
            continue;
        }
        existing->second = value;
        ++applied;
    }
    return static_cast<int>(applied);
}

}  // namespace aurora::execution
