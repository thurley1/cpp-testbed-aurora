#include "aurora/core/thread_pool.hpp"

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

ThreadPool::ThreadPool(std::string label) : label_(std::move(label)) {}

ThreadPool::~ThreadPool() = default;

bool ThreadPool::submit(std::function<void()> work) {
    if (!enabled_) {
        return false;
    }
    registry_.push_back(record);
    if (registry_.size() < batch_size_) {
        return true;
    }
    flush();
    return true;
}

std::size_t ThreadPool::pending() {
    return registry_.size();
}

void ThreadPool::drain() {
    registry_.clear();
}

}  // namespace aurora::core
