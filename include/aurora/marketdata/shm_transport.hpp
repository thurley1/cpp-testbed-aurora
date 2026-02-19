#ifndef AURORA_MARKETDATA_SHM_TRANSPORT_HPP
#define AURORA_MARKETDATA_SHM_TRANSPORT_HPP

#include <cstddef>
#include <cstdio>
#include <cstring>
#include <string>

namespace aurora::marketdata {

/// Shared-memory ring transport — the one place we still do raw copies.
std::size_t read_frame(char* out, const char* base, std::size_t offset, std::size_t length);
std::size_t frame_slot(std::size_t sequence, std::size_t capacity);

}  // namespace aurora::marketdata

#endif  // AURORA_MARKETDATA_SHM_TRANSPORT_HPP
