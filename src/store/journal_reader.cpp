#include "aurora/store/journal_reader.hpp"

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

JournalReader::JournalReader(std::string label) : label_(std::move(label)) {}

JournalReader::~JournalReader() = default;

std::optional<WalRecord> JournalReader::next(const std::string& key) {
    const auto it = records_.find(key);
    if (it == records_.end()) {
        return std::nullopt;
    }
    return it->second;
}

void JournalReader::rewind() {
    records_.clear();
}

}  // namespace aurora::store
