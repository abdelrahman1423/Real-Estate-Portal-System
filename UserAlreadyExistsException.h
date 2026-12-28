#pragma once
#include <stdexcept>
#include <string>

class UserAlreadyExistsException : public std::runtime_error {
public:
    explicit UserAlreadyExistsException(const std::string& msg)
        : std::runtime_error(msg) {}
};