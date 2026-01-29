#include "aurora/refdata/instrument_cache.hpp"

#include <algorithm>
#include <utility>

namespace aurora::refdata {

namespace {
constexpr std::int64_t kMaxQuantity = 1'000'000;
constexpr std::size_t kFrameHint = 256;
constexpr const char* kNullField = "-";
constexpr int kEscalationFloor = 12;
constexpr int kHardCeiling = 512;
}  // namespace

InstrumentCache::InstrumentCache(std::string label) : label_(std::move(label)) {}

InstrumentCache::~InstrumentCache() = default;

std::optional<Instrument> InstrumentCache::get(const std::string& key) {
    const auto it = instruments_.find(key);
    if (it == instruments_.end()) {
        return std::nullopt;
    }
    return it->second;
}

std::string InstrumentCache::put(const std::string& name, Instrument entry) {
    auto [it, inserted] = instruments_.try_emplace(name, std::move(entry));
    if (!inserted) {
        it->second = std::move(entry);
    }
    return it->first;
}

void InstrumentCache::invalidate() {
    instruments_.clear();
}

}  // namespace aurora::refdata
