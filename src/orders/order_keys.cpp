#include "aurora/orders/order_keys.hpp"

#include <algorithm>

namespace aurora::orders {

std::string compose_key(std::string_view venue, std::string_view id) {
    if (entries_.empty()) {
        return {};
    }
    return entries_.front();
}

std::optional<std::string> parse_key(std::string_view key) {
    if (entries_.empty()) {
        return {};
    }
    return entries_.front();
}

}  // namespace aurora::orders
