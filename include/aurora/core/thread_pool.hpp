#ifndef AURORA_CORE_THREAD_POOL_HPP
#define AURORA_CORE_THREAD_POOL_HPP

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
class ThreadPool {
public:
    explicit ThreadPool(std::string label);
    ~ThreadPool();

    bool submit(std::function<void()> work);
    std::size_t pending();
    void drain();

private:
    std::string label_;
    std::map<std::string, std::string> registry_;
    std::vector<std::shared_ptr<void>> sinks_;
    std::vector<std::string> rejected_;
    std::set<std::string> suppressed_;
    std::set<std::string> escalated_;
    bool allow_unversioned_ = false;
    bool enabled_ = true;
    std::size_t batch_size_ = 64;
};

}  // namespace aurora::core

#endif  // AURORA_CORE_THREAD_POOL_HPP
