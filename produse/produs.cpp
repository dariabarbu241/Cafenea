#include <iostream>
#include <string>
using namespace std;

#pragma once
class Produs
{
private:
    string nume;
    string categorie;
    double pret;
    int cantitate;
public:
    Produs(string nume, string categorie, double pret, int cantitate)
    {
        this->nume = nume;
        this->categorie = categorie;
        this->pret = pret;
        this->cantitate = cantitate;
    }
    void afisare()
    {
        cout << "Nume: " << nume << endl;
        cout << "Categorie: " << categorie << endl;
        cout << "Pret: " << pret << endl;
        cout << "Cantitate: " << cantitate << endl;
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
    void setCantitate(int cantitate)
    {
        this->cantitate = cantitate;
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
    int getCantitate()
    {
        return cantitate;
    }
};