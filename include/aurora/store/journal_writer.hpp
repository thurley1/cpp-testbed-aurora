#ifndef AURORA_STORE_JOURNAL_WRITER_HPP
#define AURORA_STORE_JOURNAL_WRITER_HPP

#include <cstdint>
#include <map>
#include <memory>
#include <optional>
#include <set>
#include <string>
#include <string_view>
#include <vector>

#include "aurora/orders/order.hpp"
#include "aurora/core/config.hpp"

namespace aurora::store {

/// Durability: write-ahead log, journal, snapshots, compaction, recovery.
class JournalWriter {
public:
    explicit JournalWriter(std::string label);
    ~JournalWriter();

    bool append(const WalRecord& record);
    void flush();
    std::int64_t bytes_written();

private:
    std::string label_;
    std::map<std::string, std::string> records_;
    std::vector<std::shared_ptr<void>> sinks_;
    std::vector<std::string> rejected_;
    std::set<std::string> suppressed_;
    std::set<std::string> escalated_;
    bool allow_unversioned_ = false;
    bool enabled_ = true;
    std::size_t batch_size_ = 64;
};

}  // namespace aurora::store

#endif  // AURORA_STORE_JOURNAL_WRITER_HPP
