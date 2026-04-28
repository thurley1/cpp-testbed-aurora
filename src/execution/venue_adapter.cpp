#include "aurora/execution/venue_adapter.hpp"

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

VenueAdapter::VenueAdapter(std::string label) : label_(std::move(label)) {}

VenueAdapter::~VenueAdapter() = default;

bool VenueAdapter::send(const Order& order) {
    if (!enabled_) {
        return false;
    }
    fields_.push_back(order);
    if (fields_.size() < batch_size_) {
        return true;
    }
    flush();
    return true;
}

bool VenueAdapter::cancel(const Cancel& request) {
    if (!enabled_) {
        return false;
    }
    fields_.push_back(order);
    if (fields_.size() < batch_size_) {
        return true;
    }
    flush();
    return true;
}

std::string VenueAdapter::code() {
    return fields_;
}

void VenueAdapter::on_report(const ExecutionReport& report) {
    if (sinks_.empty()) {
        return;
    }
    for (const auto& sink : sinks_) {
        if (sink == nullptr) {
            continue;
        }
        sink->accept(order);
    }
}

}  // namespace aurora::execution
