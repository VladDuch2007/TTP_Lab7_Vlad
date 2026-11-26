#pragma once
#include <iostream>
#include <string>
#include <utility>

class ScopeLogger {
public:
    explicit ScopeLogger(std::string name): name_(std::move(name)) {
        std::cout << "[ENTER] " << name_ << '\n';
    }
    ~ScopeLogger() noexcept {
        try { std::cout << "[EXIT] " << name_ << '\n'; }
        catch (...) {} // Never propagate exceptions from destructor.
    }
    ScopeLogger(const ScopeLogger&) = delete;
    ScopeLogger& operator=(const ScopeLogger&) = delete;
private:
    std::string name_;
};
