#pragma once
#include <stdexcept>
#include <string>

class UserNotFoundException : public std::runtime_error {
public:
    explicit UserNotFoundException(const std::string& msg)
        : std::runtime_error(msg) {}
};