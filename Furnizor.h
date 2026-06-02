#ifndef FURNIZOR_H
#define FURNIZOR_H

#include <string>

class Furnizor {
private:
    int id;
    std::string nume;
    std::string contact;
public:
    // Constructor implicit (avem nevoie de el pentru map-ul din STL)
    Furnizor() : id(0), nume("Necunoscut"), contact("-") {}

    // Constructor complet
    Furnizor(int id, std::string nume, std::string contact)
        : id(id), nume(nume), contact(contact) {
    }

    std::string getNume() const { return nume; }
    std::string getContact() const { return contact; }
};

#endif