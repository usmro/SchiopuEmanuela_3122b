#  Proietc POO -  Sistem de Monitorizare a Stocurilor unui Depozit  (Tema 3122B)

Sistem modern de management și monitorizare a stocurilor unui depozit dezvoltat în **C++** utilizând conceptele Programării Orientate pe Obiecte (POO) și componentele librăriei standard STL. 
---

##  Caracteristici și Funcționalități

### 🔹 Cerințe Obligatorii (Bază)
* **Gestiune Eficientă cu STL:** Utilizarea containerului `std::unordered_map` bazat pe Hash Table pentru căutarea, adăugarea și eliminarea produselor în timp constant $O(1)$.
* **Supraîncărcarea Operatorilor:** Automatizarea procesului de restock și vânzare prin supraîncărcarea operatorilor `+=` și `-=` direct pe obiectele din clasa `Produs`.
* **Sistem Robust de Excepții:** Tratarea cazurilor de eroare prin excepții custom (ex: adăugare ID duplicat, eliminare ID inexistent, vânzare peste stocul disponibil).
* **Rapoarte în Timp Real:** Generarea instantanee a listei cu produsele al căror stoc a scăzut sub pragul critic de alertă.

### 🔸 Cerințe Facultative (Avansate)
* **Șabloane (Templates):** Clasa template `Tranzactie<TP>` care acceptă structuri de tip `Intrare` sau `Iesire` pentru jurnalizarea dinamică a acțiunilor pe stoc.
* **Asociere Obiecte:** Modelarea relației de asociere dintre clasa `Produs` și clasa `Furnizor`.
* **Algoritm de Recomandare:** Extragerea și sortarea crescătoare a produselor critice utilizând `std::sort` și funcții Lambda în funcție de cantitatea rămasă.
* **Teste Unitare:** Validarea automată a logicii de business și a declanșării corecte a excepțiilor la pornirea aplicației utilizând macrocomanda `assert`.

---

##  Concepte POO Aplicate

1.  **Încapsulare:** Datele membre (atributele private precum `id`, `cantitate`, `pret`) sunt protejate împotriva modificărilor accidentale din exterior, accesul fiind permis exclusiv prin metode publice de tip Getter și operatori dedicați.
2.  **Tratarea Excepțiilor:** Separarea logicii de business de logica de tratare a erorilor prin ierarhii derivate din `std::runtime_error`.
3.  **Programare Generică (Templates):** Reutilizarea codului prin parametrizarea tipului tranzacțiilor, eliminând duplicarea de cod pentru intrări și ieșiri.

---

## 📁 Structura Proiectului

```text
├── include/
│   ├── Produs.h        # Definirea clasei Produs și a operatorilor
│   ├── Depozit.h       # Gestiunea stocului prin unordered_map STL
│   ├── Furnizor.h      # Clasa entității furnizor asociată produsului
│   ├── Tranzactie.h    # Clasa template pentru jurnalizarea fluxului
│   └── Exceptions.h    # Excepțiile custom (ProdusExistentException, etc.)
├── src/
│   ├── Produs.cpp      # Implementarea metodelor clasei Produs
│   ├── Depozit.cpp     # Implementarea logicii depozitului și algoritmilor
│   └── main.cpp        # Testele unitare și meniul interactiv CLI
├── CMakeLists.txt      # Rețeta de configurare cross-platform CMake
└── README.md           # Documentația oficială a proiectului
