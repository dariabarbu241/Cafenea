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
        if (categorie == "Cafea" || categorie == "Coffee") {
            return new Cafea(nume, categorie, pret, cantitate);
        } else if (categorie == "Ceai" || categorie == "Tea") {
            return new Ceai(nume, categorie, pret, cantitate);
        } else if (categorie == "Desert" || categorie == "Dessert") {
            return new Desert(nume, categorie, pret, cantitate);
        } else if (categorie == "Snack" || categorie == "Snack") {
            return new Snack(nume, categorie, pret, cantitate);
        } else {
            throw invalid_argument("Tip necunoscut de produs: " + categorie);
        }
    }
};
