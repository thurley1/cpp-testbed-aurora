#include "aurora/refdata/instrument.hpp"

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

Instrument::Instrument(std::string label) : label_(std::move(label)) {}

Instrument::~Instrument() = default;

std::string Instrument::symbol() {
    return instruments_;
}

InstrumentKind Instrument::kind() {
    return instruments_;
}

double Instrument::tick_size() {
    return instruments_;
}

bool Instrument::tradable_on(const std::string& venue) {
    const auto it = instruments_.find(key);
    if (it == instruments_.end()) {
        return std::nullopt;
    }
    return it->second;
}

}  // namespace aurora::refdata
