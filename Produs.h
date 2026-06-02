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
    Furnizor furnizor; // Fiecare produs are un furnizor asociat

public:
    Produs();
    Produs(int id, std::string nume, int cantitate, double pret, int pragAlerta, Furnizor f = Furnizor());

    // Getteri (ca să putem citi datele private din exterior)
    int getId() const;
    std::string getNume() const;
    int getCantitate() const;
    double getPret() const;
    int getPragAlerta() const;
    Furnizor getFurnizor() const;

    bool esteSubPrag() const;

    // Supraîncărcarea operatorilor (cerință obligatorie)
    Produs& operator+=(int qty);
    Produs& operator-=(int qty);
};

#endif