#include "Depozit.h"
#include "Exceptions.h"
#include <iostream>
#include <algorithm>

void Depozit::adaugaProdus(const Produs& p) {
    // Verificăm dacă ID-ul există deja în map
    if (stoc.find(p.getId()) != stoc.end()) {
        throw ProdusExistentException("Eroare: Exista deja un produs cu ID-ul " + std::to_string(p.getId()));
    }
    stoc[p.getId()] = p;
}

void Depozit::eliminaProdus(int id) {
    if (stoc.find(id) == stoc.end()) {
        throw ProdusInexistentException("Eroare: Nu putem sterge. Produsul cu ID-ul " + std::to_string(id) + " nu exista!");
    }
    stoc.erase(id);
}

void Depozit::actualizeazaCantitate(int id, int cantitate, bool esteRestock) {
    if (stoc.find(id) == stoc.end()) {
        throw ProdusInexistentException("Eroare: Produsul cu ID-ul " + std::to_string(id) + " nu exista!");
    }

    if (esteRestock) {
        stoc[id] += cantitate; // Aici se apelează operatorul += din clasa Produs
    }
    else {
        stoc[id] -= cantitate; // Aici se apelează operatorul -= din clasa Produs
    }
}

void Depozit::genereazaRaportAlerte() const {
    std::cout << "\n=== RAPORT PRODUSE SUB PRAG ALERTA ===\n";
    bool gasit = false;
    for (const auto& pereche : stoc) {
        if (pereche.second.esteSubPrag()) {
            std::cout << "ID: " << pereche.second.getId()
                << " | Nume: " << pereche.second.getNume()
                << " | Stoc: " << pereche.second.getCantitate()
                << " (Prag: " << pereche.second.getPragAlerta() << ")\n";
            gasit = true;
        }
    }
    if (!gasit) std::cout << "Toate produsele au stocuri suficiente.\n";
}

void Depozit::afiseazaToateProdusele() const {
    std::cout << "\n=== INVENTAR DEPOZIT ===\n";
    for (const auto& pereche : stoc) {
        const auto& p = pereche.second;
        std::cout << "ID: " << p.getId() << " | " << p.getNume()
            << " | Cantitate: " << p.getCantitate() << " | Pret: " << p.getPret() << " lei"
            << " | Furnizor: " << p.getFurnizor().getNume() << "\n";
    }
}

std::vector<Produs> Depozit::sugereazaRecomandari() const {
    std::vector<Produs> deRecomandat;
    for (const auto& pereche : stoc) {
        if (pereche.second.esteSubPrag()) {
            deRecomandat.push_back(pereche.second);
        }
    }
    // Sortăm produsele crescător după cantitate utilizând std::sort din <algorithm>
    std::sort(deRecomandat.begin(), deRecomandat.end(), [](const Produs& a, const Produs& b) {
        return a.getCantitate() < b.getCantitate();
        });
    return deRecomandat;
}