#ifndef EXCEPTIONS_H
#define EXCEPTIONS_H

#include <stdexcept>
#include <string>

class ProdusInexistentException : public std::runtime_error {
public:
    explicit ProdusInexistentException(const std::string& msg) : std::runtime_error(msg) {}
};

class StocInsuficientException : public std::runtime_error {
public:
    explicit StocInsuficientException(const std::string& msg) : std::runtime_error(msg) {}
};

#endif