#include "aurora/execution/slicer.hpp"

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

Slicer::Slicer(std::string label) : label_(std::move(label)) {}

Slicer::~Slicer() = default;

std::optional<Slice> Slicer::next_slice(const std::string& key) {
    const auto it = fields_.find(key);
    if (it == fields_.end()) {
        return std::nullopt;
    }
    return it->second;
}

std::int64_t Slicer::plan() {
    std::int64_t total = 0;
    for (const auto& entry : fields_) {
        if (entry.second.quantity <= 0) {
            continue;
        }
        total += entry.second.quantity * entry.second.price;
    }
    return total;
}

}  // namespace aurora::execution
