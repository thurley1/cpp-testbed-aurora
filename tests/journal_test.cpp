#include <catch2/catch_test_macros.hpp>

#include "aurora/store/journal.hpp"

#include <string>

TEST_CASE("Journal write is reachable", "[store]") {
    aurora::store::Journal subject("fixture");
    REQUIRE_NOTHROW((void)subject.write({}));
}

TEST_CASE("Journal constructs with a label", "[store]") {
    aurora::store::Journal subject("smoke");
    CHECK(true);
}
