#include <iostream>
#include <string>
#include "barista.cpp"
#include "ospatar.cpp"
#include "manager.cpp"
using namespace std;

class AngajatFactory {
public:
    // Modificare funcție pentru a returna obiecte direct, nu pointere
    static Angajat* creeazaAngajat(const string& nume, const string& functie,
                                    const string& ora_inceput, const string& ora_sfarsit) {
        if (functie == "Barista") {
            return new Barista(nume, ora_inceput, ora_sfarsit);
        } else if (functie == "Ospatar") {
            return new Ospatar(nume, ora_inceput, ora_sfarsit);
        } else if (functie == "Manager") {
            return new Manager(nume, ora_inceput, ora_sfarsit);
        } else {
            throw invalid_argument("Tip necunoscut de angajat: " + functie);
        }
    }
};
