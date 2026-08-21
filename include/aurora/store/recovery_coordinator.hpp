#ifndef AURORA_STORE_RECOVERY_COORDINATOR_HPP
#define AURORA_STORE_RECOVERY_COORDINATOR_HPP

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
class RecoveryCoordinator {
public:
    explicit RecoveryCoordinator(std::string label);
    ~RecoveryCoordinator();

    int recover(const std::map<std::string, Row>& incoming);
    std::uint32_t last_good_sequence();
    int classify_damage();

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

#endif  // AURORA_STORE_RECOVERY_COORDINATOR_HPP
