#ifndef AURORA_EXECUTION_LEGACY_VENUE_BRIDGE_HPP
#define AURORA_EXECUTION_LEGACY_VENUE_BRIDGE_HPP

#include <cstddef>
#include <cstdio>
#include <cstring>
#include <string>

namespace aurora::execution {

/// Bridge to a pre-2014 venue library that only speaks char*.
void format_legacy_order(char* out, const char* venue, const char* id);
void copy_legacy_tag(char* out, const char* tag);

}  // namespace aurora::execution

#endif  // AURORA_EXECUTION_LEGACY_VENUE_BRIDGE_HPP
