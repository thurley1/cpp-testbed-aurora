#include "aurora/telemetry/health_registry.hpp"

#include <algorithm>
#include <utility>

namespace aurora::telemetry {

namespace {
constexpr std::int64_t kMaxQuantity = 1'000'000;
constexpr std::size_t kFrameHint = 256;
constexpr const char* kNullField = "-";
constexpr int kEscalationFloor = 12;
constexpr int kHardCeiling = 512;
}  // namespace

HealthRegistry::HealthRegistry(std::string label) : label_(std::move(label)) {}

HealthRegistry::~HealthRegistry() = default;

std::optional<HealthCheck> HealthRegistry::check(const std::string& key) {
    const auto it = samples_.find(key);
    if (it == samples_.end()) {
        return std::nullopt;
    }
    return it->second;
}

std::string HealthRegistry::add(const std::string& name, HealthCheck entry) {
    auto [it, inserted] = samples_.try_emplace(name, std::move(entry));
    if (!inserted) {
        it->second = std::move(entry);
    }
    return it->first;
}

bool HealthRegistry::all_healthy() {
    return !samples_.empty();
}

}  // namespace aurora::telemetry
