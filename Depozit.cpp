#include "Depozit.h"
#include "Exceptions.h"
#include <iostream>
#include <algorithm>
#include <fstream>
#include <sstream>
#include <iomanip>

static const std::string RESET = "\033[0m";
static const std::string BOLD = "\033[1m";
static const std::string BEIGE = "\033[97m";
static const std::string GREEN_W = "\033[32m";
static const std::string BROWN_W = "\033[33m";
static const std::string ORANGE_W = "\033[93m";
static const std::string SLATE = "\033[90m";


//procentul de stoc ramas -- grafic

std::string genereazaIndicatorStoc(int cantitate, int prag) {
    if (cantitate == 0) return ORANGE_W + "[GOL]            " + RESET;
    std::string indicator = "[";
    double procent = (double)cantitate / (double)(prag > 0 ? prag * 2 : 10);
    if (procent > 1.0) procent = 1.0;

    int segmente = 8;
    int pline = static_cast<int>(procent * segmente);
    if (pline < 1 && cantitate > 0) pline = 1;

    if (cantitate < prag) indicator += ORANGE_W;
    else indicator += GREEN_W;

    for (int i = 0; i < pline; i++) indicator += "=";
    indicator += SLATE;
    for (int i = pline; i < segmente; i++) indicator += ".";
    indicator += RESET + "]";

    return indicator + "     ";
}

void Depozit::salveazaInFisier(const std::string& numeFisier) const {
    std::ofstream f(numeFisier, std::ios::trunc);
    if (!f.is_open()) return;
    for (const auto& pereche : stoc) {
        const auto& p = pereche.second;
        f << p.getId() << ","
            << p.getNume() << ","
            << p.getCantitate() << ","
            << p.getPret() << ","
            << p.getPragAlerta() << ","
            << p.getFurnizor().getId() << ","
            << p.getFurnizor().getNume() << ","
            << p.getFurnizor().getContact() << "\n";
    }
    f.close();
}

void Depozit::incarcaDinFisier(const std::string& numeFisier) {
    std::ifstream f(numeFisier);
    if (!f.is_open()) return;
    std::string linie;
    stoc.clear();

    while (std::getline(f, linie)) {
        if (linie.empty()) continue;
        std::stringstream ss(linie);
        std::string idStr, nume, cantStr, pretStr, pragStr;
        std::string idFurnizorStr, numeFurnizor, contactFurnizor;

        std::getline(ss, idStr, ',');
        std::getline(ss, nume, ',');
        std::getline(ss, cantStr, ',');
        std::getline(ss, pretStr, ',');
        std::getline(ss, pragStr, ',');

        std::getline(ss, idFurnizorStr, ',');
        std::getline(ss, numeFurnizor, ',');
        std::getline(ss, contactFurnizor);

        if (!contactFurnizor.empty() && contactFurnizor.back() == '\r') {
            contactFurnizor.pop_back();
        }

        if (!idStr.empty()) {
            int idF = idFurnizorStr.empty() ? 0 : std::stoi(idFurnizorStr);
            if (numeFurnizor.empty()) numeFurnizor = "Necunoscut";
            if (contactFurnizor.empty()) contactFurnizor = "-";

            Furnizor f_construct(idF, numeFurnizor, contactFurnizor);
            Produs p_nou(std::stoi(idStr), nume, std::stoi(cantStr), std::stod(pretStr), std::stoi(pragStr), f_construct);
            stoc[std::stoi(idStr)] = p_nou;
        }
    }
    f.close();
}

void Depozit::adaugaProdus(const Produs& p)
{
    stoc[p.getId()] = p;
}

void Depozit::eliminaProdus(int id) {
    if (stoc.find(id) == stoc.end())
        throw ProdusInexistentException("ID-ul specificat nu exista.");
    stoc.erase(id); //stergerea propriu zisa
}

void Depozit::actualizeazaCantitate(int id, int cantitate, bool esteRestock) {
    if (stoc.find(id) == stoc.end())
        throw ProdusInexistentException("ID-ul specificat nu exista.");
    if (esteRestock) stoc[id] += cantitate; else stoc[id] -= cantitate;
}

bool Depozit::existaId(int id) const {
    return stoc.find(id) != stoc.end();
}

//opt6
void Depozit::genereazaRaportAlerte() const {
    std::cout << BEIGE << "\n  +" << std::string(66, '-') << "+\n";
    std::cout << "  | " << BOLD << ORANGE_W << std::left << std::setw(64) << "RAPORT ANOMALII: RAPORT CRITIC STOC SUB LIMITA" << RESET << BEIGE << " |\n";
    std::cout << "  +" << std::string(66, '-') << "+\n";
    bool gasit = false;
    for (const auto& pereche : stoc) {
        if (pereche.second.esteSubPrag()) {
            std::cout << "  | " << std::left << "ID: " << std::setw(6) << pereche.second.getId()
                << " | Produs: " << std::setw(20) << pereche.second.getNume()
                << " | Stoc: " << ORANGE_W << std::setw(5) << pereche.second.getCantitate() << RESET << BEIGE
                << " | Limita: " << std::setw(5) << pereche.second.getPragAlerta() << " |\n";
            gasit = true;
        }
    }
    if (!gasit) std::cout << "  | [OK] Toate produsele se afla in parametri nominali.            |\n";
    std::cout << "  +" << std::string(66, '-') << "+\n" << RESET;
}


//opt1-- tabel
void Depozit::afiseazaToateProdusele() const {
    std::cout << BEIGE << "\n  +" << std::string(90, '-') << "+\n";
    std::cout << "  | " << BOLD << BROWN_W << std::left << std::setw(88) << "RAPORT GENERAL INVENTAR" << RESET << BEIGE << " |\n";
    std::cout << "  +" << std::string(90, '-') << "+\n";
    std::cout << "  | " << std::left
        << std::setw(6) << "ID"
        << std::setw(18) << "DENUMIRE PRODUS"
        << std::setw(13) << "STOC ACTUAL"
        << std::setw(13) << "PRET UNITAR"
        << std::setw(15) << "GRAFIC STATUS"
        << std::setw(25) << "FURNIZOR (CONTACT)" << "|\n";
    std::cout << "  +" << std::string(90, '-') << "+\n";

    for (const auto& pereche : stoc) {
        const auto& p = pereche.second;
        std::string graficStoc = genereazaIndicatorStoc(p.getCantitate(), p.getPragAlerta());
        std::string infoFurnizor = p.getFurnizor().getNume() + " (" + p.getFurnizor().getContact() + ")";

        std::cout << "  | " << std::left
            << std::setw(6) << ("#" + std::to_string(p.getId()))
            << BOLD << std::setw(18) << p.getNume() << RESET << BEIGE
            << std::setw(13) << (std::to_string(p.getCantitate()) + " buc.")
            << BROWN_W << std::setw(13) << (std::to_string((int)p.getPret()) + " RON") << RESET << BEIGE;

        std::cout << std::left << std::setw(15) << graficStoc << RESET << BEIGE
            << std::setw(25) << infoFurnizor << "|\n";
    }
    std::cout << "  +" << std::string(90, '-') << "+\n";
    std::cout << "  | Total repere active in sistem: " << BOLD << GREEN_W << std::setw(56) << stoc.size() << RESET << BEIGE << "|\n";
    std::cout << "  +" << std::string(90, '-') << "+\n" << RESET;
}

//opt7
std::vector<Produs> Depozit::sugereazaRecomandari() const {
    std::vector<Produs> deRecomandat;
    for (const auto& pereche : stoc) {
        if (pereche.second.esteSubPrag()) deRecomandat.push_back(pereche.second);
    }
    std::sort(deRecomandat.begin(), deRecomandat.end(), [](const Produs& a, const Produs& b) {
        return a.getCantitate() < b.getCantitate();
        });
    return deRecomandat;
}