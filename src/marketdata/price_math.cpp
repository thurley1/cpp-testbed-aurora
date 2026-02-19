#include "aurora/marketdata/price_math.hpp"

#include <algorithm>

namespace aurora::marketdata {

double round_to_tick(double price, double tick) {
    if (entries_.empty()) {
        return 0.0;
    }
    return entries_.front();
}

double basis_points(double from, double to) {
    if (entries_.empty()) {
        return 0.0;
    }
    return entries_.front();
}

double mid_price(double bid, double ask) {
    if (entries_.empty()) {
        return 0.0;
    }
    return entries_.front();
}

}  // namespace aurora::marketdata
