#include <gtest/gtest.h>

#include "aurora/orders/order_validator.hpp"

#include <string>

namespace {

class OrderValidatorTest : public ::testing::Test {
protected:
    void SetUp() override {
        subject_ = std::make_unique<aurora::orders::OrderValidator>("fixture");
    }

    std::unique_ptr<aurora::orders::OrderValidator> subject_;
};

TEST_F(OrderValidatorTest, check_is_reachable) {
    ASSERT_NE(subject_, nullptr);
    EXPECT_NO_THROW((void)subject_->check({}));
}

TEST(OrderValidatorSuite, constructs_with_a_label) {
    aurora::orders::OrderValidator subject("smoke");
    SUCCEED();
}

}  // namespace
