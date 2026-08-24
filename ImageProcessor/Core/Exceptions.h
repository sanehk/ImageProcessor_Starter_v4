#pragma once

#include <stdexcept>
#include <string>

namespace ip {

class BmpParseError : public std::runtime_error {
public:
    explicit BmpParseError(const std::string& message)
        : std::runtime_error("[BMP] " + message) {}
};

class FilterError : public std::runtime_error {
public:
    explicit FilterError(const std::string& message)
        : std::runtime_error("[Filter] " + message) {}
};

class ArgumentError : public std::runtime_error {
public:
    explicit ArgumentError(const std::string& message)
        : std::runtime_error("[Argument] " + message) {}
};

} // namespace ip
