#ifndef AURORA_CORE_RESULT_HPP
#define AURORA_CORE_RESULT_HPP

#include <cstdint>
#include <map>
#include <memory>
#include <optional>
#include <set>
#include <string>
#include <string_view>
#include <vector>

namespace aurora::core {

/// Cross-cutting primitives: clock, config, logging, pooling, results. Header-only by construction — a template's definition must be visible.
template <typename T>
class Result {
public:
    bool ok() const {
        return !registry_.empty();
    }

    const T& value() const {
        return registry_;
    }

    ErrorCode error() const {
        return registry_;
    }

private:
    std::vector<T> registry_;
};

}  // namespace aurora::core

#endif  // AURORA_CORE_RESULT_HPP
