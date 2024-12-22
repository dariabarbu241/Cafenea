#include <iostream>
#include <string>
#include <memory>
#include "cafea.cpp"
#include "ceai.cpp"
#include "desert.cpp"
#include "snack.cpp"
using namespace std;

class ProdusFactory {
public:
    static Produs* creeazaProdus(const string& categorie, const string& nume, const double& pret, const int& cantitate) {
        if (categorie == "Cafea") {
            return new Cafea(nume, categorie, pret, cantitate);
        } else if (categorie == "Ceai") {
            return new Ceai(nume, categorie, pret, cantitate);
        } else if (categorie == "Desert") {
            return new Desert(nume, categorie, pret, cantitate);
        } else if (categorie == "Snack") {
            return new Snack(nume, categorie, pret, cantitate);
        } else {
            throw invalid_argument("Tip necunoscut de produs: " + categorie);
        }
    }
};
