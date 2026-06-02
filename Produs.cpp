#include "Produs.h"
#include "Exceptions.h"

Produs::Produs() : id(0), nume(""), cantitate(0), pret(0.0), pragAlerta(0), furnizor(Furnizor()) {}

Produs::Produs(int id, std::string nume, int cantitate, double pret, int pragAlerta, Furnizor furnizor)
    : id(id), nume(nume), cantitate(cantitate), pret(pret), pragAlerta(pragAlerta), furnizor(furnizor) {
}

int Produs::getId() const { return id; }
std::string Produs::getNume() const { return nume; }
int Produs::getCantitate() const { return cantitate; }
double Produs::getPret() const { return pret; }
int Produs::getPragAlerta() const { return pragAlerta; }
Furnizor Produs::getFurnizor() const { return furnizor; }

bool Produs::esteSubPrag() const { return cantitate < pragAlerta; }

//adupa aprovizionare marim cantitatea curenta
Produs& Produs::operator+=(int cant) {
    this->cantitate += cant;
    return *this;
}

//verifica daca avem destule produse de vanzare, daca nu va returna msg de eroare
Produs& Produs::operator-=(int cant) {
    if (this->cantitate - cant < 0) {
        throw StocInsuficientException("Eroare: Stocul nu poate deveni negativ!");
    }
    this->cantitate -= cant;
    return *this;
}