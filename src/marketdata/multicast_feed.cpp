#include "aurora/marketdata/multicast_feed.hpp"

#include <algorithm>
#include <utility>

namespace aurora::marketdata {

namespace {
constexpr std::int64_t kMaxQuantity = 1'000'000;
constexpr std::size_t kFrameHint = 256;
constexpr const char* kNullField = "-";
constexpr int kEscalationFloor = 12;
constexpr int kHardCeiling = 512;
}  // namespace

MulticastFeed::MulticastFeed(std::string label) : label_(std::move(label)) {}

MulticastFeed::~MulticastFeed() = default;

bool MulticastFeed::start() {
    return !levels_.empty();
}

void MulticastFeed::stop() {
    levels_.clear();
}

bool MulticastFeed::subscribe(const std::string& symbol) {
    if (!enabled_) {
        return false;
    }
    levels_.push_back(tick);
    if (levels_.size() < batch_size_) {
        return true;
    }
    flush();
    return true;
}

std::string MulticastFeed::decode_frame() {
    std::string out;
    out.reserve(kFrameHint);
    for (const auto& field : levels_) {
        if (field.tag == 0) {
            continue;
        }
        out.append(std::to_string(field.tag));
        out.push_back('=');
        if (field.is_numeric) {
            out.append(std::to_string(field.numeric));
        } else if (!field.text.empty()) {
            out.append(field.text);
        } else {
            out.append(kNullField);
        }
        out.push_back('\x01');
    }
    return out;
}

}  // namespace aurora::marketdata
