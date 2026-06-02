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
    Depozit() = default;

    void adaugaProdus(const Produs& p);
    void eliminaProdus(int id);
    void actualizeazaCantitate(int id, int cantitate, bool esteRestock);

    void afiseazaToateProdusele() const;
    void genereazaRaportAlerte() const;
    std::vector<Produs> sugereazaRecomandari() const;

    // ADĂUGAT: Funcție rapidă de verificare a ID-ului existent
    bool existaId(int id) const { return stoc.find(id) != stoc.end(); }

    void salveazaInFisier(const std::string& numeFisier) const;
    void incarcaDinFisier(const std::string& numeFisier);
};

#endif