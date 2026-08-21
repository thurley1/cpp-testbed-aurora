#ifndef AURORA_STORE_SNAPSHOT_HPP
#define AURORA_STORE_SNAPSHOT_HPP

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
class Snapshot {
public:
    explicit Snapshot(std::string label) : label_(std::move(label)) {}

    std::uint32_t sequence() const {
        return records_;
    }

    std::int64_t size_bytes() const {
        return records_;
    }

private:
    std::string label_;
    std::vector<std::string> records_;
};

}  // namespace aurora::store

#endif  // AURORA_STORE_SNAPSHOT_HPP
