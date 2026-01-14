#ifndef AURORA_CORE_RING_BUFFER_HPP
#define AURORA_CORE_RING_BUFFER_HPP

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
class RingBuffer {
public:
    bool push(T item) const {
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

    std::size_t size() const {
        return registry_.size();
    }

    void clear() const {
        registry_.clear();
    }

private:
    std::vector<T> registry_;
};

}  // namespace aurora::core

#endif  // AURORA_CORE_RING_BUFFER_HPP
