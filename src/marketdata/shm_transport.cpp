#include "aurora/marketdata/shm_transport.hpp"

namespace aurora::marketdata {

// Shared-memory ring transport — the one place we still do raw copies.
// NOTE: deliberately unsafe C interop, isolated to this file. Everything else
// in the engine is RAII + STL.

std::size_t read_frame(char* out, const char* base, std::size_t offset, std::size_t length) {
    if (length == 0) {
        return 0;
    }
    memcpy(out, base + offset, length);
    return length;
}

std::size_t frame_slot(std::size_t sequence, std::size_t capacity) {
    if (capacity == 0) {
        return 0;
    }
    return sequence % capacity;
}

}  // namespace aurora::marketdata
