#include "RegressionDataset.h"
#include "RegressionExceptions.h"
#include <cmath>
#include <stdexcept>
#include <utility>

std::vector<regression::Observation> RegressionDataset::prepare(
        std::vector<double> x, std::vector<double> y) {
    if (x.size()!=y.size()) throw std::invalid_argument("X and Y sizes differ");
    if (x.size()<2) throw InsufficientDataException(x.size());
    std::vector<regression::Observation> out;
    out.reserve(x.size());
    for(std::size_t i=0; i<x.size(); ++i) {
        if(!std::isfinite(x[i])) throw InvalidObservationException(i,"x",x[i]);
        if(!std::isfinite(y[i])) throw InvalidObservationException(i,"y",y[i]);
        out.push_back({x[i],y[i]});
    }
    return out;
}
RegressionDataset::RegressionDataset(std::vector<double> x, std::vector<double> y)
    : observations_(prepare(std::move(x),std::move(y))) {
    model_=regression::linearRegression(observations_);
}
void RegressionDataset::replaceObservations(std::vector<double> x, std::vector<double> y) {
#ifdef LAB7_INJECT_BUG
    // Intentionally wrong experimental version: violates strong exception guarantee.
    observations_.clear();
    for (std::size_t i=0;i<x.size() && i<y.size();++i)
        observations_.push_back({x[i],y[i]});
    auto newPoints=prepare(std::move(x),std::move(y));
    model_=regression::linearRegression(newPoints);
    observations_.swap(newPoints);
#else
    // Strong guarantee: prepare everything before committing any changes.
    auto newPoints=prepare(std::move(x),std::move(y));
    auto newModel=regression::linearRegression(newPoints);
    observations_.swap(newPoints); // noexcept with the default allocator
    model_=newModel;                // trivially non-throwing assignment
#endif
}
