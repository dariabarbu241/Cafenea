#include <iostream>
#include <string>
using namespace std;

class Produs
{
private:
    string nume;
    string categorie;
    double pret;
public:
    Produs(string nume, string categorie, double pret)
    {
        this->nume = nume;
        this->categorie = categorie;
        this->pret = pret;
    }
    void afisare()
    {
        cout << "Nume: " << nume << endl;
        cout << "Categorie: " << categorie << endl;
        cout << "Pret: " << pret << endl;
    }
    void setNume(string nume)
    {
        this->nume = nume;
    }
    void setCategorie(string categorie)
    {
        this->categorie = categorie;
    }
    void setPret(double pret)
    {
        this->pret = pret;
    }
    string getNume()
    {
        return nume;
    }
    string getCategorie()
    {
        return categorie;
    }
    double getPret()
    {
        return pret;
    }
};