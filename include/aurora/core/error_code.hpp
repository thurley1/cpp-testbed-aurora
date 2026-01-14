#ifndef AURORA_CORE_ERROR_CODE_HPP
#define AURORA_CORE_ERROR_CODE_HPP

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
enum class ErrorCode {
    Unknown,
    Active,
    Suspended,
    Retired,
};

}  // namespace aurora::core

#endif  // AURORA_CORE_ERROR_CODE_HPP
