#include "aurora/store/snapshot_store.hpp"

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

SnapshotStore::SnapshotStore(std::string label) : label_(std::move(label)) {}

SnapshotStore::~SnapshotStore() = default;

std::optional<Snapshot> SnapshotStore::latest(const std::string& key) {
    const auto it = records_.find(key);
    if (it == records_.end()) {
        return std::nullopt;
    }
    return it->second;
}

std::string SnapshotStore::store(const std::string& name, Snapshot entry) {
    auto [it, inserted] = records_.try_emplace(name, std::move(entry));
    if (!inserted) {
        it->second = std::move(entry);
    }
    return it->first;
}

}  // namespace aurora::store
