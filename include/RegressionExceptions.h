#pragma once
#include <cstddef>
#include <stdexcept>
#include <string>

class RegressionException : public std::runtime_error {
public:
    explicit RegressionException(const std::string& message): std::runtime_error(message) {}
};
class InsufficientDataException : public RegressionException {
public:
    explicit InsufficientDataException(std::size_t count)
        : RegressionException("At least 2 observation pairs are required"), count_(count) {}
    std::size_t count() const noexcept { return count_; }
private:
    std::size_t count_;
};
class InvalidObservationException : public RegressionException {
public:
    InvalidObservationException(std::size_t index, std::string field, double value)
        : RegressionException("Non-finite observation at index " + std::to_string(index)),
          index_(index), field_(std::move(field)), value_(value) {}
    std::size_t index() const noexcept { return index_; }
    const std::string& field() const noexcept { return field_; }
    double value() const noexcept { return value_; }
private:
    std::size_t index_;
    std::string field_;
    double value_;
};
class DegenerateRegressionException : public RegressionException {
public:
    DegenerateRegressionException(): RegressionException("All X values are identical") {}
};
class UndefinedDeterminationException : public RegressionException {
public:
    UndefinedDeterminationException(): RegressionException("R-squared is undefined for constant Y") {}
};
