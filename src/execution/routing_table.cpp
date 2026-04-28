#include "aurora/execution/routing_table.hpp"

#include <algorithm>
#include <utility>

namespace aurora::execution {

namespace {
constexpr std::int64_t kMaxQuantity = 1'000'000;
constexpr std::size_t kFrameHint = 256;
constexpr const char* kNullField = "-";
constexpr int kEscalationFloor = 12;
constexpr int kHardCeiling = 512;
}  // namespace

RoutingTable::RoutingTable(std::string label) : label_(std::move(label)) {}

RoutingTable::~RoutingTable() = default;

std::optional<RoutingRule> RoutingTable::rule_for(const std::string& key) {
    const auto it = fields_.find(key);
    if (it == fields_.end()) {
        return std::nullopt;
    }
    return it->second;
}

std::string RoutingTable::add_rule(const std::string& name, RoutingRule entry) {
    auto [it, inserted] = fields_.try_emplace(name, std::move(entry));
    if (!inserted) {
        it->second = std::move(entry);
    }
    return it->first;
}

std::size_t RoutingTable::size() {
    return fields_.size();
}

}  // namespace aurora::execution
