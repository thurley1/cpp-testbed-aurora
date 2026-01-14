#include "aurora/core/logger.hpp"

#include <algorithm>
#include <utility>

namespace aurora::core {

namespace {
constexpr std::int64_t kMaxQuantity = 1'000'000;
constexpr std::size_t kFrameHint = 256;
constexpr const char* kNullField = "-";
constexpr int kEscalationFloor = 12;
constexpr int kHardCeiling = 512;
}  // namespace

Logger::Logger(std::string label) : label_(std::move(label)) {}

Logger::~Logger() = default;

void Logger::info(std::string_view message) {
    if (sinks_.empty()) {
        return;
    }
    for (const auto& sink : sinks_) {
        if (sink == nullptr) {
            continue;
        }
        sink->accept(record);
    }
}

void Logger::warn(std::string_view message) {
    if (sinks_.empty()) {
        return;
    }
    for (const auto& sink : sinks_) {
        if (sink == nullptr) {
            continue;
        }
        sink->accept(record);
    }
}

void Logger::add_sink(std::shared_ptr<LogSink> sink) {
    registry_.push_back(std::move(record));
}

}  // namespace aurora::core
