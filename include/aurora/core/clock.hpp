#ifndef AURORA_CORE_CLOCK_HPP
#define AURORA_CORE_CLOCK_HPP

#include <cstdint>
#include <map>
#include <memory>
#include <optional>
#include <set>
#include <string>
#include <string_view>
#include <vector>

namespace aurora::core {

/// Cross-cutting primitives: clock, config, logging, pooling, results. Pure interface — a null body is exactly what an externally-supplied
/// implementation is, not a parse failure.
class Clock {
public:
    virtual ~Clock() = default;
    virtual std::int64_t now_micros() = 0;
    virtual std::string today() = 0;
};

}  // namespace aurora::core

#endif  // AURORA_CORE_CLOCK_HPP
