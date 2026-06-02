#ifndef TRANZACTIE_H
#define TRANZACTIE_H

#include <iostream>
#include <string>

struct Intrare {};
struct Iesire {};

template <typename T>
class Tranzactie {
private:
    int idProdus;
    int cantitate;

public:
    Tranzactie(int id, int cant) : idProdus(id), cantitate(cant) {}
    void afiseazaDetalii() const {
        std::cout << "\033[90m[Tranzactie generic]\033[0m Reper #" << idProdus << " -> Cantitate: " << cantitate << "\n";
    }
};

template <>
class Tranzactie<Intrare> {
private:
    int idProdus;
    int cantitate;

public:
    Tranzactie(int id, int cant) : idProdus(id), cantitate(cant) {}
    void afiseazaDetalii() const {
        std::cout << "\033[32m\033[1m[INTRARE STOC / APROVIZIONARE]\033[0m S-au receptionat +" << cantitate << " unitati pentru produsul #" << idProdus << ".\n";
    }
};

template <>
class Tranzactie<Iesire> {
private:
    int idProdus;
    int cantitate;

public:
    Tranzactie(int id, int cant) : idProdus(id), cantitate(cant) {}
    void afiseazaDetalii() const {
        std::cout << "\033[93m\033[1m[IESIRE STOC / LIVRARE]\033[0m S-au expediat -" << cantitate << " unitati din produsul #" << idProdus << ".\n";
    }
};

#endif