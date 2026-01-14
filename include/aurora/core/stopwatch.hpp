#ifndef AURORA_CORE_STOPWATCH_HPP
#define AURORA_CORE_STOPWATCH_HPP

#include <cstdint>
#include <map>
#include <memory>
#include <optional>
#include <set>
#include <string>
#include <string_view>
#include <vector>

namespace aurora::core {

/// Cross-cutting primitives: clock, config, logging, pooling, results.
class Stopwatch {
public:
    explicit Stopwatch(std::string label) : label_(std::move(label)) {}

    std::int64_t elapsed_micros() const {
        return registry_;
    }

    void reset() const {
        registry_.clear();
    }

private:
    std::string label_;
    std::vector<std::string> registry_;
};

}  // namespace aurora::core

#endif  // AURORA_CORE_STOPWATCH_HPP
