#include <catch2/catch_test_macros.hpp>

#include "aurora/execution/fix_codec.hpp"

#include <string>

TEST_CASE("FixCodec checksum_ok is reachable", "[execution]") {
    aurora::execution::FixCodec subject("fixture");
    REQUIRE_NOTHROW((void)subject.checksum_ok(""));
}

TEST_CASE("FixCodec constructs with a label", "[execution]") {
    aurora::execution::FixCodec subject("smoke");
    CHECK(true);
}
