#include "Regression.h"
#include "RegressionExceptions.h"
#include <cmath>
#include <limits>
#include <stdexcept>

namespace {
double checked(long double value) {
    if (!std::isfinite(value) ||
        value > static_cast<long double>(std::numeric_limits<double>::max()) ||
        value < -static_cast<long double>(std::numeric_limits<double>::max())) {
        throw std::overflow_error("Regression result is not finite");
    }
    return static_cast<double>(value);
}
}
namespace regression {
Model linearRegression(const std::vector<Observation>& points) {
    if (points.size() < 2) throw InsufficientDataException(points.size());
    long double xsum = 0, ysum = 0;
    for (std::size_t i=0; i<points.size(); ++i) {
        if (!std::isfinite(points[i].x))
            throw InvalidObservationException(i, "x", points[i].x);
        if (!std::isfinite(points[i].y))
            throw InvalidObservationException(i, "y", points[i].y);
        xsum += static_cast<long double>(points[i].x);
        ysum += static_cast<long double>(points[i].y);
    }
    const long double mx=xsum/points.size(), my=ysum/points.size();
    long double sxx=0, sxy=0, syy=0;
    for (const auto& p:points) {
        const long double dx=static_cast<long double>(p.x)-mx;
        const long double dy=static_cast<long double>(p.y)-my;
        sxx += dx*dx;
        sxy += dx*dy;
        syy += dy*dy;
    }
    if (sxx==0) throw DegenerateRegressionException();
    if (syy==0) throw UndefinedDeterminationException();
    const long double slope=sxy/sxx;
    const long double intercept=my-slope*mx;
    long double rss=0;
    for(const auto& p:points) {
        const long double estimate=slope*p.x+intercept;
        const long double diff=static_cast<long double>(p.y)-estimate;
        rss+=diff*diff;
    }
    // Floating point rounding can lead to insignificant overshoot above 1.
    long double score=1-rss/syy;
    if(score>1 && score<1+1e-12L) score=1;
    return Model{checked(slope),checked(intercept),checked(score)};
}
double predict(const Model& model, double x) {
    if (!std::isfinite(x)) throw std::invalid_argument("Prediction X must be finite");
    return checked(static_cast<long double>(model.slope)*x + model.intercept);
}
double rSquared(const Model& model) noexcept {return model.rSquared;}
std::vector<double> residuals(const std::vector<Observation>& observations, const Model& model) {
    std::vector<double> output;
    output.reserve(observations.size());
    for (const auto& p:observations) {
        if(!std::isfinite(p.y)) throw std::invalid_argument("Y must be finite");
        output.push_back(checked(static_cast<long double>(p.y)-predict(model,p.x)));
    }
    return output;
}
}
