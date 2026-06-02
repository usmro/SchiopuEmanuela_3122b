#include <iostream>
#include <cassert>
#include <iomanip>
#include <algorithm>
#include <string>
#include "Depozit.h"
#include "Tranzactie.h"
#include "Exceptions.h"

// ============================================================================
// PALETA DE CULORI CALDE, DISCRETE (FĂRĂ STRIDENȚE)
// ============================================================================
static const std::string RESET = "\033[0m";
static const std::string BOLD = "\033[1m";
static const std::string BEIGE = "\033[97m";   // Text principal cald
static const std::string GREEN_W = "\033[32m";   // Verde cald (succes, stoc sigur)
static const std::string BROWN_W = "\033[33m";   // Maro-Auriu (pentru linii, structură și titluri)
static const std::string ORANGE_W = "\033[93m";   // Portocaliu stins (pentru alerte/critice)
static const std::string SLATE = "\033[90m";   // Gri închis pentru elemente secundare

const std::string FISIER_STOC = "stoc.txt";

void ruleazaTesteUnitare() {
    std::cout << SLATE << "  [Sistem] " << RESET << "Verificare integritate module... ";
    Depozit dep;
    Furnizor f(1, "Test SRL", "test@test.com");
    Produs p(99, "Piesa Test", 10, 50, 5, f);
    dep.adaugaProdus(p);

    assert(dep.existaId(99) == true);
    assert(dep.existaId(100) == false);
    std::cout << GREEN_W << BOLD << "OK\n" << RESET;
}

void afiseazaTitluCaligrafic() {
    std::cout << BROWN_W << BOLD << "\n";
    std::cout << "  __  __             _ _             _                               \n";
    std::cout << " |  \\/  |           (_) |           (_)                              \n";
    std::cout << " | \\  / | ___  _ __  _| |_ ___  _ __ _ ______ _ _ __ ___  __ _       \n";
    std::cout << " | |\\/| |/ _ \\| '_ \\| | __/ _ \\| '__| |_  / _` | '__/ _ \\/ _` |      \n";
    std::cout << " | |  | | (_) | | | | | || (_) | |  | |/ / (_| | | |  __/ (_| |      \n";
    std::cout << " |_|  |_|\\___/|_| |_|_|\\__\\___/|_|  |_/___\\__,_|_|  \\___|\\__,_|      \n";
    std::cout << "                                                                     \n";
    std::cout << "                      _____                      _ _                 \n";
    std::cout << "                     |  __ \\                    (_) |                \n";
    std::cout << "                     | |  | | ___ _ __   ___ _____| |_ _   _ _       \n";
    std::cout << "                     | |  | |/ _ \\ '_ \\ / _ \\_  / | __| | | | |      \n";
    std::cout << "                     | |__| |  __/ |_) | (_) / /| | |_| |_| | |      \n";
    std::cout << "                     |_____/ \\___| .__/ \\___/___|_|\\__|\\__,_|_|      \n";
    std::cout << "                                 | |                                 \n";
    std::cout << "                                 |_|                                 \n" << RESET;
}

// Funcție pentru ecranul de autentificare
bool autentificare(std::string& rolUtilizator) {
    std::string username, password;
    int incercari = 3;

    while (incercari > 0) {
        std::cout << BEIGE << "\n  +" << std::string(42, '-') << "+\n";
        std::cout << "  | " << BOLD << BROWN_W << std::left << std::setw(40) << "AUTENTIFICARE SECURIZATA SISTEM" << RESET << BEIGE << " |\n";
        std::cout << "  +" << std::string(42, '-') << "+\n";
        std::cout << "    Username: ";
        std::cin >> username;
        std::cout << "    Parola:   ";
        std::cin >> password;
        std::cout << BEIGE << "  +" << std::string(42, '-') << "+\n" << RESET;

        if (username == "admin" && password == "1234") {
            rolUtilizator = "SEF";
            std::cout << "\n  " << GREEN_W << BOLD << "[Succes]" << RESET << " Autentificat ca: Administrator (Sef)\n";
            return true;
        }
        else if (username == "angajat" && password == "5678") {
            rolUtilizator = "ANGAJAT";
            std::cout << "\n  " << GREEN_W << BOLD << "[Succes]" << RESET << " Autentificat ca: Angajat\n";
            return true;
        }
        else {
            incercari--;
            std::cout << ORANGE_W << "\n  [Eroare] Date incorecte! Incercari ramase: " << incercari << "\n" << RESET;
        }
    }
    return false;
}

int main() {
    ruleazaTesteUnitare();

    Depozit depozit;
    Furnizor f_implicit(10, "TechDistributie SRL", "office@tech.ro");
    depozit.incarcaDinFisier(FISIER_STOC);

    std::string rolCurent = "";

    // Rulăm ecranul de login. Dacă eșuează de 3 ori, aplicația se închide.
    if (!autentificare(rolCurent)) {
        std::cout << ORANGE_W << "\n  [Sistem Blocat] Prea multe incercari esuate. Inchidere.\n" << RESET;
        return 0;
    }

    std::cout << SLATE << "\n  Apasati Enter pentru a incarca interfata...";
    std::cin.ignore(1000, '\n');
    std::cin.get();
#ifdef _WIN32
    std::system("cls");
#else
    std::system("clear");
#endif

    int optiune;
    do {
        afiseazaTitluCaligrafic();

        // Header personalizat în funcție de cine este logat
        std::cout << BEIGE << "  +" << std::string(51, '-') << "+\n";
        std::string etichetaRol = "PANOU CENTRAL - ROL: " + rolCurent;
        std::cout << "  | " << BOLD << BROWN_W << std::left << std::setw(49) << etichetaRol << RESET << BEIGE << " |\n";
        std::cout << "  +" << std::string(51, '-') << "+\n";

        // Meniul arată toate opțiunile, dar cele restricționate au un marker discret [SLATE] dacă ești angajat
        std::cout << "  | " << std::left << std::setw(49) << "[1] Vizualizare Raport Inventar Complet" << " |\n";
        std::cout << "  | " << (rolCurent == "SEF" ? BEIGE : SLATE) << std::left << std::setw(49) << "[2] Inregistrare Produs Nou (Doar Sef)" << RESET << BEIGE << " |\n";
        std::cout << "  | " << (rolCurent == "SEF" ? BEIGE : SLATE) << std::left << std::setw(49) << "[3] Eliminare Produs din Gestionare (Doar Sef)" << RESET << BEIGE << " |\n";
        std::cout << "  | " << std::left << std::setw(49) << "[4] Operatiune Aprovizionare (Intrare)" << " |\n";
        std::cout << "  | " << std::left << std::setw(49) << "[5] Operatiune Vanzare / Livrare (Iesire)" << " |\n";
        std::cout << "  | " << (rolCurent == "SEF" ? BEIGE : SLATE) << std::left << std::setw(49) << "[6] Scanare Alerte Stoc Critic (Doar Sef)" << RESET << BEIGE << " |\n";
        std::cout << "  | " << (rolCurent == "SEF" ? BEIGE : SLATE) << std::left << std::setw(49) << "[7] Generare Sugestii de Re-comanda (Doar Sef)" << RESET << BEIGE << " |\n";
        std::cout << "  |" << std::string(51, '.') << "|\n";
        std::cout << "  | " << ORANGE_W << std::left << std::setw(49) << "[0] Inchidere Securizata Aplicatie" << RESET << BEIGE << " |\n";
        std::cout << "  +" << std::string(51, '-') << "+\n" << RESET;

        std::cout << "\n  Selectati optiunea: ";
        std::cin >> optiune;

        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(1000, '\n');
            optiune = -1;
            std::cout << ORANGE_W << "\n  [Eroare] Input invalid! Introduceti o cifra din meniu.\n" << RESET;
            goto skip_logic;
        }

        // ============================================================================
        // FILTRARE ȘI VERIFICARE PERMISIUNI PE BAZĂ DE ROL
        // ============================================================================
        if (rolCurent == "ANGAJAT" && (optiune == 2 || optiune == 3 || optiune == 6 || optiune == 7)) {
            std::cout << ORANGE_W << BOLD << "\n  [ACCES RESTRICȚIONAT]" << RESET << " Nu aveti permisiunile necesare (Rol: Angajat).\n";
            std::cout << "  Contactati Administratorul (Seful) pentru modificari de nomenclator.\n";
            goto skip_logic;
        }

        try {
            if (optiune == 1) {
                depozit.afiseazaToateProdusele();
            }
            else if (optiune == 2) {
                int id, cant, prag; double pret; std::string nume;
                std::cout << "\n  +" << std::string(40, '-') << "+\n";
                std::cout << "  | " << BOLD << GREEN_W << std::left << std::setw(38) << "FORMULAR INTRODUCERE PRODUS NOU" << RESET << " |\n";
                std::cout << "  +" << std::string(40, '-') << "+\n";

                std::cout << "    ID unic produs: "; std::cin >> id;
                if (std::cin.fail()) { std::cin.clear(); std::cin.ignore(1000, '\n'); throw std::invalid_argument("ID-ul trebuie sa fie un numar!"); }

                if (depozit.existaId(id)) {
                    std::cout << ORANGE_W << BOLD << "\n  [AVERTISMENT] ID-ul #" << id << " este deja utilizat!\n" << RESET;
                    goto skip_logic;
                }

                std::cin.ignore(1000, '\n');
                std::cout << "    Denumire produs: "; std::getline(std::cin, nume);
                std::cout << "    Cantitate initiala: "; std::cin >> cant;
                std::cout << "    Pret unitar (RON): "; std::cin >> pret;
                std::cout << "    Prag alerta minim: "; std::cin >> prag;

                if (cant < 0 || pret < 0 || prag < 0) throw std::invalid_argument("Valorile negative nu sunt permise.");

                depozit.adaugaProdus(Produs(id, nume, cant, pret, prag, f_implicit));
                depozit.salveazaInFisier(FISIER_STOC);
                std::cout << "\n  " << GREEN_W << BOLD << "[Succes]" << RESET << " Produsul a fost salvat in tabel.\n";
            }
            else if (optiune == 3) {
                int id;
                std::cout << "\n  Stergere produs. Introduceti ID: "; std::cin >> id;
                depozit.eliminaProdus(id);
                depozit.salveazaInFisier(FISIER_STOC);
                std::cout << "\n  " << GREEN_W << BOLD << "[Succes]" << RESET << " Inregistrarea a fost eliminata.\n";
            }
            else if (optiune == 4) {
                int id, cant;
                std::cout << "\n  Aprovizionare. ID Produs: "; std::cin >> id;
                std::cout << "  Cantitate adaugata: "; std::cin >> cant;
                if (cant <= 0) throw std::invalid_argument("Cantitatea trebuie sa fie pozitiva.");

                depozit.actualizeazaCantitate(id, cant, true);
                depozit.salveazaInFisier(FISIER_STOC);
                std::cout << "\n  " << GREEN_W << BOLD << "[Succes]" << RESET << " Stoc actualizat.\n  ";
                Tranzactie<Intrare> tx(id, cant); tx.afiseazaDetalii();
            }
            else if (optiune == 5) {
                int id, cant;
                std::cout << "\n  Vanzare. ID Produs: "; std::cin >> id;
                std::cout << "  Cantitate livrata: "; std::cin >> cant;
                if (cant <= 0) throw std::invalid_argument("Cantitatea trebuie sa fie pozitiva.");

                depozit.actualizeazaCantitate(id, cant, false);
                depozit.salveazaInFisier(FISIER_STOC);
                std::cout << "\n  " << GREEN_W << BOLD << "[Succes]" << RESET << " Livrare efectuata.\n  ";
                Tranzactie<Iesire> tx(id, cant); tx.afiseazaDetalii();
            }
            else if (optiune == 6) {
                depozit.genereazaRaportAlerte();
            }
            else if (optiune == 7) {
                auto recomandari = depozit.sugereazaRecomandari();
                std::cout << "\n  +" << std::string(55, '-') << "+\n";
                std::cout << "  | " << BOLD << BROWN_W << std::left << std::setw(53) << "PROPUNERI COMANDA FURNIZOR" << RESET << " |\n";
                std::cout << "  +" << std::string(55, '-') << "+\n";
                if (recomandari.empty()) {
                    std::cout << "  | Toate stocurile sunt sigure. Nu sunt necesare comenzi. |\n";
                }
                else {
                    for (const auto& p : recomandari) {
                        std::cout << "  | " << std::left << std::setw(20) << p.getNume()
                            << " Deficit: " << ORANGE_W << std::setw(5) << p.getCantitate() << RESET
                            << " Furnizor: " << std::setw(15) << p.getFurnizor().getNume() << " |\n";
                    }
                }
                std::cout << "  +" << std::string(55, '-') << "+\n";
            }
            else if (optiune != 0) {
                std::cout << ORANGE_W << "\n  Optiune inexistenta.\n" << RESET;
            }
        }
        catch (const std::exception& e) {
            std::cout << "\n  " << ORANGE_W << BOLD << "[Eroare]" << RESET << " " << e.what() << "\n";
        }

    skip_logic:
        if (optiune != 0) {
            std::cout << SLATE << "\n  Apasati Enter pentru a reveni la meniu...";
            if (std::cin.peek() == '\n') std::cin.ignore();
            std::cin.get();
#ifdef _WIN32
            std::system("cls");
#else
            std::system("clear");
#endif
        }
    } while (optiune != 0);

    std::cout << "\n  " << GREEN_W << "Aplicatie inchisa securizat. Sesiune terminata." << RESET << "\n";
    return 0;
}
