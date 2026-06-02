#ifndef TRANZACTIE_H
#define TRANZACTIE_H

#include <string>
#include <iostream>

// Structuri simple folosite ca tip pentru template
struct Intrare { std::string descriere = "INTRARE (Restock)"; };
struct Iesire { std::string descriere = "IESIRE (Vanzare)"; };

template <typename TP>
class Tranzactie {
private:
    int idProdus;
    int cantitate;
    TP tipTranzactie; // Poate fi de tip Intrare sau Iesire
public:
    Tranzactie(int idProdus, int cantitate) : idProdus(idProdus), cantitate(cantitate) {}

    void afiseazaDetalii() const {
        std::cout << "[Tranzactie inregistrata] Produs ID: " << idProdus
            << " | Cantitate: " << cantitate
            << " | Tip: " << tipTranzactie.descriere << "\n";
    }
};

#endif