#include <gtest/gtest.h>
#include "RegressionDataset.h"
#include "RegressionExceptions.h"
#include <limits>
#include <stdexcept>

TEST(RegressionLab, FitsOriginalLab4Data) {
    RegressionDataset data({1,2,3,4,5},{5,8,11,14,17});
    EXPECT_NEAR(data.model().slope,3.0,1e-12);
    EXPECT_NEAR(data.model().intercept,2.0,1e-12);
    EXPECT_NEAR(data.predict(6.0),20.0,1e-12);
    EXPECT_NEAR(data.model().rSquared,1.0,1e-12);
}
TEST(RegressionLab, Residuals) {
    RegressionDataset data({1,2,3,4},{4,7,10,13});
    for(auto error:data.residuals()) EXPECT_NEAR(error,0.0,1e-12);
}
TEST(RegressionLab, RejectsEmptySample) {
    EXPECT_THROW((RegressionDataset({},{})),InsufficientDataException);
}
TEST(RegressionLab, RejectsSinglePair) {
    EXPECT_THROW((RegressionDataset({1},{2})),InsufficientDataException);
}
TEST(RegressionLab, RejectsMismatchedSizes) {
    EXPECT_THROW((RegressionDataset({1,2},{1})),std::invalid_argument);
}
TEST(RegressionLab, RejectsIdenticalX) {
    EXPECT_THROW((RegressionDataset({2,2,2},{1,2,3})),DegenerateRegressionException);
}
TEST(RegressionLab, RejectsNonFiniteX) {
    const double nan=std::numeric_limits<double>::quiet_NaN();
    EXPECT_THROW((RegressionDataset({1,nan,3},{2,4,6})),InvalidObservationException);
}
TEST(RegressionLab, RejectsNonFiniteY) {
    const double inf=std::numeric_limits<double>::infinity();
    EXPECT_THROW((RegressionDataset({1,2,3},{2,inf,4})),InvalidObservationException);
}
TEST(RegressionLab, RejectsUndefinedRSquared) {
    EXPECT_THROW((RegressionDataset({1,2,3},{7,7,7})),UndefinedDeterminationException);
}
TEST(RegressionLab, RejectsNonFinitePrediction) {
    RegressionDataset data({1,2,3},{3,5,7});
    const double inf=std::numeric_limits<double>::infinity();
    EXPECT_THROW(data.predict(inf),std::invalid_argument);
}
TEST(RegressionLab, ValidReplacement) {
    RegressionDataset data({1,2,3},{3,5,7});
    data.replaceObservations({1,2,3},{4,7,10});
    EXPECT_EQ(data.size(),3u);
    EXPECT_NEAR(data.model().slope,3.0,1e-12);
}
TEST(RegressionLab, StrongGuaranteeOnInvalidX) {
    RegressionDataset data({1,2,3},{3,5,7});
    const auto oldModel=data.model();
    const auto oldObservations=data.observations();
    EXPECT_THROW(data.replaceObservations({1,1,1},{3,5,7}),DegenerateRegressionException);
    EXPECT_EQ(data.size(),oldObservations.size());
    EXPECT_EQ(data.observations().at(0).x,oldObservations.at(0).x);
    EXPECT_EQ(data.observations().at(1).x,oldObservations.at(1).x);
    EXPECT_NEAR(data.model().slope,oldModel.slope,1e-12);
}
TEST(RegressionLab, StrongGuaranteeOnNonFiniteValue) {
    RegressionDataset data({1,2,3},{3,5,7});
    const auto inf=std::numeric_limits<double>::infinity();
    EXPECT_THROW(data.replaceObservations({1,2,3},{3,inf,7}),InvalidObservationException);
    EXPECT_EQ(data.observations().at(1).y,5.0);
    EXPECT_EQ(data.model().intercept,1.0);
}
TEST(RegressionLab, ReportsInvalidObservationIndex) {
    const auto nan=std::numeric_limits<double>::quiet_NaN();
    try { RegressionDataset data({1,nan,3},{2,3,4}); FAIL(); }
    catch (const InvalidObservationException& ex) {
        EXPECT_EQ(ex.index(),1u);
        EXPECT_EQ(ex.field(),"x");
    }
}
