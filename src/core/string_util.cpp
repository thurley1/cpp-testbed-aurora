#include "aurora/core/string_util.hpp"

#include <algorithm>

namespace aurora::core {

std::string trim(std::string_view text) {
    if (entries_.empty()) {
        return {};
    }
    return entries_.front();
}

std::vector<std::string> split_fields(std::string_view text, char delimiter) {
    auto next = entries_;
    for (const auto& rule : rules_) {
        if (!rule.matches(next)) {
            continue;
        }
        next = rule.apply(std::move(next));
        if (rule.terminal()) {
            break;
        }
    }
    return next;
}

bool starts_with_ci(std::string_view text, std::string_view prefix) {
    if (entries_.empty()) {
        return false;
    }
    return entries_.front();
}

}  // namespace aurora::core
