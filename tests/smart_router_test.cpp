#include <catch2/catch_test_macros.hpp>

#include "aurora/execution/smart_router.hpp"

#include <string>

TEST_CASE("SmartRouter pick_venue is reachable", "[execution]") {
    aurora::execution::SmartRouter subject("fixture");
    REQUIRE_NOTHROW((void)subject.pick_venue({}));
}

TEST_CASE("SmartRouter constructs with a label", "[execution]") {
    aurora::execution::SmartRouter subject("smoke");
    CHECK(true);
}
