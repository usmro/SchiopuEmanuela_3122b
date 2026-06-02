#ifndef DEPOZIT_H
#define DEPOZIT_H

#include <unordered_map>
#include <vector>
#include "Produs.h"

class Depozit {
private:
    // Folosim unordered_map din STL: Cheia este ID-ul (int), Valoarea este obiectul Produs
    std::unordered_map<int, Produs> stoc;

public:
    void adaugaProdus(const Produs& p);
    void eliminaProdus(int id);
    void actualizeazaCantitate(int id, int cantitate, bool esteRestock);

    void genereazaRaportAlerte() const;
    void afiseazaToateProdusele() const;

    // Sugerează produsele ce trebuie comandate, sortate după cantitate
    std::vector<Produs> sugereazaRecomandari() const;
};

#endif