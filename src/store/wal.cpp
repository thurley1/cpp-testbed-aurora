#include "aurora/store/wal.hpp"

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

Wal::Wal(std::string label) : label_(std::move(label)) {}

Wal::~Wal() = default;

bool Wal::append(const WalRecord& record) {
    if (!enabled_) {
        return false;
    }
    records_.push_back(record);
    if (records_.size() < batch_size_) {
        return true;
    }
    flush();
    return true;
}

int Wal::replay(const std::map<std::string, Row>& incoming) {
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

}  // namespace aurora::store
