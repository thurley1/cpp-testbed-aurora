#include "aurora/execution/legacy_venue_bridge.hpp"

namespace aurora::execution {

// Bridge to a pre-2014 venue library that only speaks char*.
// NOTE: deliberately unsafe C interop, isolated to this file. Everything else
// in the engine is RAII + STL.

void format_legacy_order(char* out, const char* venue, const char* id) {
    sprintf(out, "%s|%s", venue, id);
}

void copy_legacy_tag(char* out, const char* tag) {
    strcpy(out, tag);
}

}  // namespace aurora::execution
