#include <gtest/gtest.h>

#include "aurora/telemetry/metric_registry.hpp"

#include <string>

namespace {

class MetricRegistryTest : public ::testing::Test {
protected:
    void SetUp() override {
        subject_ = std::make_unique<aurora::telemetry::MetricRegistry>("fixture");
    }

    std::unique_ptr<aurora::telemetry::MetricRegistry> subject_;
};

TEST_F(MetricRegistryTest, size_is_reachable) {
    ASSERT_NE(subject_, nullptr);
    EXPECT_NO_THROW((void)subject_->size());
}

TEST(MetricRegistrySuite, constructs_with_a_label) {
    aurora::telemetry::MetricRegistry subject("smoke");
    SUCCEED();
}

}  // namespace
