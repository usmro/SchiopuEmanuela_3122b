#ifndef PRODUS_H
#define PRODUS_H

#include <string>
#include "Furnizor.h"

class Produs {
private:
    int id;
    std::string nume;
    int cantitate;
    double pret;
    int pragAlerta;
    Furnizor furnizor;

public:
    Produs();
    Produs(int id, std::string nume, int cantitate, double pret, int pragAlerta, Furnizor furnizor);

    int getId() const;
    std::string getNume() const;
    int getCantitate() const;
    double getPret() const;
    int getPragAlerta() const;
    Furnizor getFurnizor() const;

    //functia care verifica daca stocul a scazut sub parg 
    bool esteSubPrag() const;

    Produs& operator+=(int cant);
    Produs& operator-=(int cant);
};

#endif