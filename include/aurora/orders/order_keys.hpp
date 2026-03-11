#ifndef AURORA_ORDERS_ORDER_KEYS_HPP
#define AURORA_ORDERS_ORDER_KEYS_HPP

#include <cstdint>
#include <map>
#include <memory>
#include <optional>
#include <set>
#include <string>
#include <string_view>
#include <vector>

namespace aurora::orders {

std::string compose_key(std::string_view venue, std::string_view id);
std::optional<std::string> parse_key(std::string_view key);

}  // namespace aurora::orders

#endif  // AURORA_ORDERS_ORDER_KEYS_HPP
