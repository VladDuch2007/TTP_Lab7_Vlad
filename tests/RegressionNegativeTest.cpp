#include <gtest/gtest.h>
#include "RegressionDataset.h"
#include "RegressionExceptions.h"
TEST(NegativeControl, UnsafeReplacementMustPreserveOldState) {
    RegressionDataset data({1,2,3},{3,5,7});
    EXPECT_THROW(data.replaceObservations({1,1,1},{3,5,7}), DegenerateRegressionException);
    // These assertions MUST fail when LAB7_INJECT_BUG is active.
    ASSERT_EQ(data.size(),3u);
    EXPECT_DOUBLE_EQ(data.observations().at(1).x,2.0);
    EXPECT_DOUBLE_EQ(data.observations().at(2).x,3.0);
}
