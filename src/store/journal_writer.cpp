#include "aurora/store/journal_writer.hpp"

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

JournalWriter::JournalWriter(std::string label) : label_(std::move(label)) {}

JournalWriter::~JournalWriter() = default;

bool JournalWriter::append(const WalRecord& record) {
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

void JournalWriter::flush() {
    records_.clear();
}

std::int64_t JournalWriter::bytes_written() {
    std::int64_t total = 0;
    for (const auto& entry : records_) {
        if (entry.second.quantity <= 0) {
            continue;
        }
        total += entry.second.quantity * entry.second.price;
    }
    return total;
}

}  // namespace aurora::store
