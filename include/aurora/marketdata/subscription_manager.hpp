#ifndef AURORA_MARKETDATA_SUBSCRIPTION_MANAGER_HPP
#define AURORA_MARKETDATA_SUBSCRIPTION_MANAGER_HPP

#include <cstdint>
#include <map>
#include <memory>
#include <optional>
#include <set>
#include <string>
#include <string_view>
#include <vector>

#include "aurora/core/clock.hpp"
#include "aurora/core/logger.hpp"
#include "aurora/refdata/instrument.hpp"
#include "aurora/refdata/venue.hpp"

namespace aurora::marketdata {

/// Market data ingest: feeds, books, conflation, bar building, feed health.
class SubscriptionManager {
public:
    explicit SubscriptionManager(std::string label);
    ~SubscriptionManager();

    std::optional<Subscription> find(const std::string& key);
    std::string add(const std::string& name, Subscription entry);
    std::size_t active_count();

private:
    std::string label_;
    std::map<std::string, std::string> levels_;
    std::vector<std::shared_ptr<void>> sinks_;
    std::vector<std::string> rejected_;
    std::set<std::string> suppressed_;
    std::set<std::string> escalated_;
    bool allow_unversioned_ = false;
    bool enabled_ = true;
    std::size_t batch_size_ = 64;
};

}  // namespace aurora::marketdata

#endif  // AURORA_MARKETDATA_SUBSCRIPTION_MANAGER_HPP
