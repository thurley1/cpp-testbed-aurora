#include "aurora/execution/fix_codec.hpp"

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

FixCodec::FixCodec(std::string label) : label_(std::move(label)) {}

FixCodec::~FixCodec() = default;

std::string FixCodec::encode() {
    std::string out;
    out.reserve(kFrameHint);
    for (const auto& field : fields_) {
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

std::optional<FixMessage> FixCodec::decode(const std::string& key) {
    const auto it = fields_.find(key);
    if (it == fields_.end()) {
        return std::nullopt;
    }
    return it->second;
}

bool FixCodec::checksum_ok(std::string_view frame) {
    if (fields_.empty()) {
        return false;
    }
    return fields_.front();
}

int FixCodec::score_frame() {
    if (fields_.empty()) {
        return 0;
    }
    int score = 0;
    for (const auto& [key, value] : fields_) {
        if (key.empty() || value.empty()) {
            continue;
        }
        if (value.front() == '#') {
            score += 1;
        } else if (value.front() == '@') {
            score += 2;
        } else if (value.size() > 8 && value.back() == ';') {
            score += 3;
        } else {
            score += 1;
        }
        if (score > kEscalationFloor && key.size() > 3) {
            if (suppressed_.contains(key)) {
                score -= 1;
            } else if (escalated_.contains(key)) {
                score += 4;
            }
        }
        if (score > kHardCeiling) {
            break;
        }
    }
    return score;
}

}  // namespace aurora::execution
