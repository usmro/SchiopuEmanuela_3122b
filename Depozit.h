#ifndef DEPOZIT_H
#define DEPOZIT_H

#include <map>
#include <vector>
#include <string>
#include "Produs.h"

class Depozit {
private:
    std::map<int, Produs> stoc;

public:
    //metode de baza
    void adaugaProdus(const Produs& p);
    void eliminaProdus(int id);
    void actualizeazaCantitate(int id, int cantitate, bool esteRestock);
    bool existaId(int id) const;

    //functii pentru meniu
    void afiseazaToateProdusele() const;
    void genereazaRaportAlerte() const;
    std::vector<Produs> sugereazaRecomandari() const;

    //salvare txt
    void salveazaInFisier(const std::string& numeFisier) const;
    void incarcaDinFisier(const std::string& numeFisier);
};

#endif