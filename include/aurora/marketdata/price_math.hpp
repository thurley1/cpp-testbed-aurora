#ifndef AURORA_MARKETDATA_PRICE_MATH_HPP
#define AURORA_MARKETDATA_PRICE_MATH_HPP

#include <cstdint>
#include <map>
#include <memory>
#include <optional>
#include <set>
#include <string>
#include <string_view>
#include <vector>

namespace aurora::marketdata {

double round_to_tick(double price, double tick);
double basis_points(double from, double to);
double mid_price(double bid, double ask);

}  // namespace aurora::marketdata

#endif  // AURORA_MARKETDATA_PRICE_MATH_HPP
