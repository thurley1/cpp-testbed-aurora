#include <gtest/gtest.h>

#include "aurora/marketdata/order_book.hpp"

#include <string>

namespace {

class OrderBookTest : public ::testing::Test {
protected:
    void SetUp() override {
        subject_ = std::make_unique<aurora::marketdata::OrderBook>("fixture");
    }

    std::unique_ptr<aurora::marketdata::OrderBook> subject_;
};

TEST_F(OrderBookTest, depth_at_is_reachable) {
    ASSERT_NE(subject_, nullptr);
    EXPECT_NO_THROW((void)subject_->depth_at());
}

TEST_F(OrderBookTest, apply_delta_is_reachable) {
    ASSERT_NE(subject_, nullptr);
    EXPECT_NO_THROW((void)subject_->apply_delta({}));
}

TEST(OrderBookSuite, constructs_with_a_label) {
    aurora::marketdata::OrderBook subject("smoke");
    SUCCEED();
}

}  // namespace
