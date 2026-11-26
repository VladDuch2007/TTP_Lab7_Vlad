#include "RegressionDataset.h"
#include "RegressionExceptions.h"
#include "ScopeLogger.h"
#include <exception>
#include <iostream>
#include <limits>
#include <vector>

void levelThree(RegressionDataset& dataset) {
    ScopeLogger scope("level3");
    dataset.replaceObservations({1,1,1}, {3,4,5});
}
void levelTwo(RegressionDataset& dataset) {
    ScopeLogger scope("level2");
    try { levelThree(dataset); }
    catch (const RegressionException& ex) {
        std::cout << "[LOG] level2: " << ex.what() << '\n';
        throw;
    }
}
void levelOne(RegressionDataset& dataset) {
    ScopeLogger scope("level1");
    levelTwo(dataset);
}
int main() {
    try {
        RegressionDataset dataset({1,2,3,4,5},{5,8,11,14,17});
        std::cout << "Regression slope: " << dataset.model().slope << '\n';
        std::cout << "Regression intercept: " << dataset.model().intercept << '\n';
        std::cout << "Prediction for x=6: " << dataset.predict(6) << '\n';
        std::cout << "R-squared: " << dataset.model().rSquared << '\n';
        std::cout << "Residual count: " << dataset.residuals().size() << '\n';
        const double original=dataset.model().slope;
        try { levelOne(dataset); }
        catch (const DegenerateRegressionException& ex) {
            std::cout << "[MAIN] caught " << ex.what() << '\n';
        }
        catch (const RegressionException& ex) {
            std::cout << "[MAIN] regression error " << ex.what() << '\n';
        }
        catch (const std::exception& ex) {
            std::cout << "[MAIN] standard error " << ex.what() << '\n';
        }
        std::cout << "Strong guarantee preserved: " << std::boolalpha
                  << (original==dataset.model().slope && dataset.size()==5) << '\n';
        dataset.replaceObservations({1,2,3,4},{2,4,6,8});
        std::cout << "New slope: " << dataset.model().slope << '\n';
        return 0;
    } catch (const std::exception& ex) {
        std::cerr << "Unexpected error: " << ex.what() << '\n';
        return 1;
    }
}
