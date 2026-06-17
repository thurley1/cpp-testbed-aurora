#include <gtest/gtest.h>

#include "aurora/risk/position_keeper.hpp"

#include <string>

namespace {

class PositionKeeperTest : public ::testing::Test {
protected:
    void SetUp() override {
        subject_ = std::make_unique<aurora::risk::PositionKeeper>("fixture");
    }

    std::unique_ptr<aurora::risk::PositionKeeper> subject_;
};

TEST_F(PositionKeeperTest, net_exposure_is_reachable) {
    ASSERT_NE(subject_, nullptr);
    EXPECT_NO_THROW((void)subject_->net_exposure());
}

TEST(PositionKeeperSuite, constructs_with_a_label) {
    aurora::risk::PositionKeeper subject("smoke");
    SUCCEED();
}

}  // namespace
