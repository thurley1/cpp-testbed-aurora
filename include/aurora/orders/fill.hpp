#ifndef AURORA_ORDERS_FILL_HPP
#define AURORA_ORDERS_FILL_HPP

#include <cstdint>
#include <map>
#include <memory>
#include <optional>
#include <set>
#include <string>
#include <string_view>
#include <vector>

#include "aurora/core/uuid.hpp"
#include "aurora/refdata/instrument.hpp"
#include "aurora/marketdata/quote.hpp"

namespace aurora::orders {

/// Order lifecycle: validation, state transitions, fills, parent/child, routing intent.
class Fill {
public:
    explicit Fill(std::string label) : label_(std::move(label)) {}

    std::int64_t quantity() const {
        return orders_;
    }

    double price() const {
        return orders_;
    }

private:
    std::string label_;
    std::vector<std::string> orders_;
};

}  // namespace aurora::orders

#endif  // AURORA_ORDERS_FILL_HPP
