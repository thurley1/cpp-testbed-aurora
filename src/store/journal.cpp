#include "aurora/store/journal.hpp"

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

Journal::Journal(std::string label) : label_(std::move(label)) {}

Journal::~Journal() = default;

bool Journal::write(const WalRecord& record) {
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

std::optional<WalRecord> Journal::read_from(const std::string& key) {
    const auto it = records_.find(key);
    if (it == records_.end()) {
        return std::nullopt;
    }
    return it->second;
}

void Journal::truncate() {
    records_.clear();
}

}  // namespace aurora::store
