#include <gtest/gtest.h>

#include "aurora/refdata/instrument_cache.hpp"

#include <string>

namespace {

class InstrumentCacheTest : public ::testing::Test {
protected:
    void SetUp() override {
        subject_ = std::make_unique<aurora::refdata::InstrumentCache>("fixture");
    }

    std::unique_ptr<aurora::refdata::InstrumentCache> subject_;
};

TEST_F(InstrumentCacheTest, get_is_reachable) {
    ASSERT_NE(subject_, nullptr);
    EXPECT_NO_THROW((void)subject_->get("AAPL"));
}

TEST_F(InstrumentCacheTest, put_is_reachable) {
    ASSERT_NE(subject_, nullptr);
    EXPECT_NO_THROW((void)subject_->put("AAPL", {}));
}

TEST(InstrumentCacheSuite, constructs_with_a_label) {
    aurora::refdata::InstrumentCache subject("smoke");
    SUCCEED();
}

}  // namespace
