#ifndef EXCEPTIONS_H
#define EXCEPTIONS_H

#include <stdexcept>
#include <string>

// Excepție pentru când încerci să adaugi un produs cu un ID care există deja
class ProdusExistentException : public std::runtime_error {
public:
    ProdusExistentException(const std::string& msg) : std::runtime_error(msg) {}
};

// Excepție pentru când cauți un ID care nu e în baza de date
class ProdusInexistentException : public std::runtime_error {
public:
    ProdusInexistentException(const std::string& msg) : std::runtime_error(msg) {}
};

// Excepție pentru când vrei să vinzi mai mult decât ai pe stoc
class StocInsuficientException : public std::runtime_error {
public:
    StocInsuficientException(const std::string& msg) : std::runtime_error(msg) {}
};

#endif