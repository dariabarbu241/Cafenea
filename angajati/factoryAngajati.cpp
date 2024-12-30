#include <iostream>
#include <string>
#include "barista.cpp"
#include "ospatar.cpp"
#include "manager.cpp"
using namespace std;

class AngajatFactory {
public:
    static Angajat* creeazaAngajat(const string& nume, const string& functie, const string& data,
                                    const string& ora_inceput, const string& ora_sfarsit) {
        if (functie == "Barista") {
            return new Barista(nume, data, ora_inceput, ora_sfarsit);
        } else if (functie == "Ospatar" || functie == "Waiter") {
            return new Ospatar(nume, data, ora_inceput, ora_sfarsit);
        } else if (functie == "Manager") {
            return new Manager(nume, data, ora_inceput, ora_sfarsit);
        } else {
            throw invalid_argument("Tip necunoscut de angajat: " + functie);
        }
    }
};
