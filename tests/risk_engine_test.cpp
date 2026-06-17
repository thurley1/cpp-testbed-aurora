#include <gtest/gtest.h>

#include "aurora/risk/risk_engine.hpp"

#include <string>

namespace {

class RiskEngineTest : public ::testing::Test {
protected:
    void SetUp() override {
        subject_ = std::make_unique<aurora::risk::RiskEngine>("fixture");
    }

    std::unique_ptr<aurora::risk::RiskEngine> subject_;
};

TEST_F(RiskEngineTest, gate_is_reachable) {
    ASSERT_NE(subject_, nullptr);
    EXPECT_NO_THROW((void)subject_->gate({}));
}

TEST_F(RiskEngineTest, checks_is_reachable) {
    ASSERT_NE(subject_, nullptr);
    EXPECT_NO_THROW((void)subject_->checks());
}

TEST(RiskEngineSuite, constructs_with_a_label) {
    aurora::risk::RiskEngine subject("smoke");
    SUCCEED();
}

}  // namespace
