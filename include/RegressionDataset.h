#pragma once
#include "Regression.h"
#include <cstddef>
#include <vector>

class RegressionDataset {
public:
    RegressionDataset(std::vector<double> x, std::vector<double> y);
    std::size_t size() const noexcept { return observations_.size(); } // no-throw
    const std::vector<regression::Observation>& observations() const noexcept { return observations_; }
    const regression::Model& model() const noexcept { return model_; }
    double predict(double x) const { return regression::predict(model_, x); }
    std::vector<double> residuals() const { return regression::residuals(observations_, model_); }
    // Strong guarantee: either both observations and model change, or neither changes.
    void replaceObservations(std::vector<double> x, std::vector<double> y);
private:
    static std::vector<regression::Observation> prepare(std::vector<double> x,
                                                         std::vector<double> y);
    std::vector<regression::Observation> observations_;
    regression::Model model_{};
};
