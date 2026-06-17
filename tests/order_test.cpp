#include <gtest/gtest.h>

#include "aurora/orders/order.hpp"

#include <string>

namespace {

class OrderTest : public ::testing::Test {
protected:
    void SetUp() override {
        subject_ = std::make_unique<aurora::orders::Order>("fixture");
    }

    std::unique_ptr<aurora::orders::Order> subject_;
};

TEST_F(OrderTest, transition_is_reachable) {
    ASSERT_NE(subject_, nullptr);
    EXPECT_NO_THROW((void)subject_->transition({}));
}

TEST_F(OrderTest, quantity_is_reachable) {
    ASSERT_NE(subject_, nullptr);
    EXPECT_NO_THROW((void)subject_->quantity());
}

TEST(OrderSuite, constructs_with_a_label) {
    aurora::orders::Order subject("smoke");
    SUCCEED();
}

}  // namespace
