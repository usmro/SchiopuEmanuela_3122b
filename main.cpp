#include <iostream>
#include <cassert>
#include <iomanip>
#include "Depozit.h"
#include "Tranzactie.h"
#include "Exceptions.h"

// Culori ANSI pentru un stil minimalist si modern
const std::string RESET = "\033[0m";
const std::string ROSU = "\033[31m";
const std::string VERDE = "\033[32m";
const std::string GALBEN = "\033[33m";
const std::string ALBASTRU = "\033[34m";
const std::string CIAN = "\033[36m";
const std::string BOLD = "\033[1m";

void ruleazaTesteUnitare() {
    std::cout << CIAN << "  [sistem] " << RESET << "Verificare teste logice... ";
    Depozit dep;
    Furnizor f(1, "Test SRL", "test@test.com");
    Produs p(99, "Piesa Test", 10, 50, 5, f);
    dep.adaugaProdus(p);

    try {
        dep.adaugaProdus(p);
        assert(false);
    }
    catch (const ProdusExistentException&) {
        assert(true);
    }
    std::cout << VERDE << "instalate cu succes.\n" << RESET;
}

int main() {
    ruleazaTesteUnitare();

    Depozit depozit;
    Furnizor f_implicit(10, "TechDistributie SRL", "office@tech.ro");

    // Produse initiale pentru demo-ul live
    depozit.adaugaProdus(Produs(1, "Laptop ASUS Rog", 3, 4200, 5, f_implicit));
    depozit.adaugaProdus(Produs(2, "Mouse Wireless Razer", 15, 120, 4, f_implicit));
    depozit.adaugaProdus(Produs(3, "Tastatura Mecanica", 2, 200, 3, f_implicit));

    int optiune;
    do {
        // --- DESIGN MINIMALIST TEXT-ONLY (FARA SEMNE DE INTREBARE) ---
        std::cout << "\n" << BOLD << CIAN << "  === DEPOZIT SMART ===" << RESET << "\n\n";
        std::cout << "  " << CIAN << "1." << RESET << " Inventar complet\n";
        std::cout << "  " << VERDE << "2." << RESET << " Adauga produs nou\n";
        std::cout << "  " << ROSU << "3." << RESET << " Sterge un produs\n";
        std::cout << "  " << ALBASTRU << "4." << RESET << " Intrare stoc (Aprovizionare)\n";
        std::cout << "  " << GALBEN << "5." << RESET << " Iesire stoc (Vanzare)\n";
        std::cout << "  " << ROSU << "6." << RESET << " Alerte stoc critic\n";
        std::cout << "  " << GALBEN << "7." << RESET << " Sugestii re-comanda\n";
        std::cout << "  " << CIAN << "0." << RESET << " Inchide aplicatia\n";
        std::cout << "\n  " << BOLD << "> Alege: " << RESET;
        std::cin >> optiune;

        try {
            if (optiune == 1) {
                depozit.afiseazaToateProdusele();
            }
            else if (optiune == 2) {
                int id, cant, prag; double pret; std::string nume;
                std::cout << "\n" << VERDE << "  * Date produs nou:" << RESET << "\n";
                std::cout << "    ID unic: "; std::cin >> id;
                std::cin.ignore(1000, '\n');
                std::cout << "    Nume: "; std::getline(std::cin, nume);
                std::cout << "    Cantitate: "; std::cin >> cant;
                std::cout << "    Pret (RON): "; std::cin >> pret;
                std::cout << "    Prag alerta: "; std::cin >> prag;

                depozit.adaugaProdus(Produs(id, nume, cant, pret, prag, f_implicit));
                std::cout << VERDE << "\n    [OK] Produs inregistrat cu succes.\n" << RESET;
            }
            else if (optiune == 3) {
                int id;
                std::cout << "\n" << ROSU << "  * Sterge Produs:" << RESET << "\n";
                std::cout << "    Introduceti ID-ul: "; std::cin >> id;
                depozit.eliminaProdus(id);
                std::cout << VERDE << "    [OK] Produs eliminat.\n" << RESET;
            }
            else if (optiune == 4) {
                int id, cant;
                std::cout << "\n" << ALBASTRU << "  * Aprovizionare (Intrare):" << RESET << "\n";
                std::cout << "    ID Produs: "; std::cin >> id;
                std::cout << "    Cantitate: "; std::cin >> cant;
                depozit.actualizeazaCantitate(id, cant, true);
                std::cout << VERDE << "    ";
                Tranzactie<Intrare> tx(id, cant);
                tx.afiseazaDetalii();
                std::cout << RESET;
            }
            else if (optiune == 5) {
                int id, cant;
                std::cout << "\n" << GALBEN << "  * Vanzare (Iesire):" << RESET << "\n";
                std::cout << "    ID Produs: "; std::cin >> id;
                std::cout << "    Cantitate: "; std::cin >> cant;
                depozit.actualizeazaCantitate(id, cant, false);
                std::cout << VERDE << "    ";
                Tranzactie<Iesire> tx(id, cant);
                tx.afiseazaDetalii();
                std::cout << RESET;
            }
            else if (optiune == 6) {
                depozit.genereazaRaportAlerte();
            }
            else if (optiune == 7) {
                auto recomandari = depozit.sugereazaRecomandari();
                std::cout << "\n  " << GALBEN << "* Sugestii de re-comanda (Sortate crescator dupa stoc):" << RESET << "\n";
                if (recomandari.empty()) {
                    std::cout << "    Toate stocurile sunt in siguranta.\n";
                }
                else {
                    std::cout << "\n    " << std::left << std::setw(25) << "Nume Produs"
                        << std::setw(15) << "Stoc Actual"
                        << "Furnizor\n";
                    std::cout << "    -----------------------------------------------------\n";
                    for (const auto& p : recomandari) {
                        std::cout << "    " << std::left << std::setw(25) << p.getNume()
                            << ROSU << std::setw(15) << p.getCantitate() << RESET
                            << p.getFurnizor().getNume() << "\n";
                    }
                }
            }
        }
        catch (const std::exception& e) {
            std::cout << "\n  " << ROSU << BOLD << "[!]" << RESET << ROSU << " " << e.what() << RESET << "\n";
        }

        if (optiune != 0) {
            std::cout << "\n  Apasca Enter pentru a te intoarce la meniu...";
            std::cin.ignore(1000, '\n');
            std::cin.get();

#ifdef _WIN32
            std::system("cls");
#else
            std::system("clear");
#endif
        }

    } while (optiune != 0);

    std::cout << "\n  " << VERDE << "Aplicatie oprita cu succes. Sesiune inchisa." << RESET << "\n";
    return 0;
}