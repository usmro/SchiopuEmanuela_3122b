#include "Produs.h"
#include "Exceptions.h"

Produs::Produs() : id(0), nume(""), cantitate(0), pret(0.0), pragAlerta(0) {}

Produs::Produs(int id, std::string nume, int cantitate, double pret, int pragAlerta, Furnizor f)
    : id(id), nume(nume), cantitate(cantitate), pret(pret), pragAlerta(pragAlerta), furnizor(f) {
}

int Produs::getId() const { return id; }
std::string Produs::getNume() const { return nume; }
int Produs::getCantitate() const { return cantitate; }
double Produs::getPret() const { return pret; }
int Produs::getPragAlerta() const { return pragAlerta; }
Furnizor Produs::getFurnizor() const { return furnizor; }

bool Produs::esteSubPrag() const { return cantitate < pragAlerta; }

// Adăugare stoc (Restock)
Produs& Produs::operator+=(int qty) {
    this->cantitate += qty;
    return *this;
}

// Scădere stoc (Vânzare) - Aici verificăm dacă avem destule produse
Produs& Produs::operator-=(int qty) {
    if (this->cantitate < qty) {
        throw StocInsuficientException("Eroare: Stoc insuficient in depozit!");
    }
    this->cantitate -= qty;
    return *this;
}