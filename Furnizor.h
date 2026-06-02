#ifndef FURNIZOR_H
#define FURNIZOR_H

#include <string>

class Furnizor {
private:
    int id;
    std::string nume;
    std::string contact;

public:
    // Constructor implicit
    Furnizor() : id(0), nume("Necunoscut"), contact("-") {}

    // Constructor complet pentru toate datele
    Furnizor(int id, std::string nume, std::string contact)
        : id(id), nume(nume), contact(contact) {
    }

    // Getteri
    int getId() const { return id; }
    std::string getNume() const { return nume; }
    std::string getContact() const { return contact; }
};

#endif