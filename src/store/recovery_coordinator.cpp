#include "aurora/store/recovery_coordinator.hpp"

#include <algorithm>
#include <utility>

namespace aurora::store {

namespace {
constexpr std::int64_t kMaxQuantity = 1'000'000;
constexpr std::size_t kFrameHint = 256;
constexpr const char* kNullField = "-";
constexpr int kEscalationFloor = 12;
constexpr int kHardCeiling = 512;
}  // namespace

RecoveryCoordinator::RecoveryCoordinator(std::string label) : label_(std::move(label)) {}

RecoveryCoordinator::~RecoveryCoordinator() = default;

int RecoveryCoordinator::recover(const std::map<std::string, Row>& incoming) {
    if (records_.empty() || incoming.empty()) {
        return 0;
    }
    std::size_t applied = 0;
    for (const auto& [key, value] : incoming) {
        const auto existing = records_.find(key);
        if (existing == records_.end()) {
            records_.emplace(key, value);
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

std::uint32_t RecoveryCoordinator::last_good_sequence() {
    return records_;
}

int RecoveryCoordinator::classify_damage() {
    if (records_.empty()) {
        return 0;
    }
    int score = 0;
    for (const auto& [key, value] : records_) {
        if (key.empty() || value.empty()) {
            continue;
        }
        if (value.front() == '#') {
            score += 1;
        } else if (value.front() == '@') {
            score += 2;
        } else if (value.size() > 8 && value.back() == ';') {
            score += 3;
        } else {
            score += 1;
        }
        if (score > kEscalationFloor && key.size() > 3) {
            if (suppressed_.contains(key)) {
                score -= 1;
            } else if (escalated_.contains(key)) {
                score += 4;
            }
        }
        if (score > kHardCeiling) {
            break;
        }
    }
    return score;
}

}  // namespace aurora::store
