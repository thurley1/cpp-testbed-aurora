#ifndef AURORA_CORE_LOG_SINK_HPP
#define AURORA_CORE_LOG_SINK_HPP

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
class LogSink {
public:
    virtual ~LogSink() = default;
    virtual void accept(const LogRecord& record) = 0;
};

}  // namespace aurora::core

#endif  // AURORA_CORE_LOG_SINK_HPP
