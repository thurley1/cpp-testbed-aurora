#include "aurora/execution/fix_message.hpp"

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

FixMessage::FixMessage(std::string label) : label_(std::move(label)) {}

FixMessage::~FixMessage() = default;

std::optional<std::string> FixMessage::field(const std::string& key) {
    const auto it = fields_.find(key);
    if (it == fields_.end()) {
        return std::nullopt;
    }
    return it->second;
}

std::string FixMessage::encode() {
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

std::string FixMessage::msg_type() {
    return fields_;
}

}  // namespace aurora::execution
