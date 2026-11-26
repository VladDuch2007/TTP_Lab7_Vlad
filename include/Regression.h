#pragma once
#include <vector>

namespace regression {
struct Observation { double x; double y; };
struct Model { double slope; double intercept; double rSquared; };

// Functions preserved conceptually from laboratory work 4.
Model linearRegression(const std::vector<Observation>& observations);
double predict(const Model& model, double x);
double rSquared(const Model& model) noexcept;
std::vector<double> residuals(const std::vector<Observation>& observations,
                              const Model& model);
}
