#include <iostream>
#include <string>
#include "../angajati/angajat.cpp"
#include "../produse/produs.cpp"
#include "comanda.cpp"
#include <map>
#include <sstream>
#include <vector>
using namespace std;

class Cafenea
{
private:
    string oras;
    vector<Angajat> angajati;  // Vector de obiecte Angajat
    vector<Produs> produse;    // Vector de obiecte Produs
    vector<Comanda> comenzi;   // Vector de obiecte Comanda
    map<string, double> preturi;

public:
    Cafenea(string nume)
    {
        this->oras = nume;  // Aici presupun că vrei să atribui orașul primit ca parametru
    }

    void setAngajati(vector<Angajat> angajati)
    {
        this->angajati = angajati;
    }

    void setProduse(vector<Produs> produse)
    {
        this->produse = produse;
    }

    void setComenzi(vector<Comanda> comenzi)
    {
        this->comenzi = comenzi;
    }

    void afisare()
    {
        cout << "Oras cafenea: " << oras << endl;
        cout << "Angajati: " << endl;
        for (int i = 0; i < angajati.size(); i++)
        {
            angajati[i].afisare();
        }
        cout << "Produse: " << endl;
        for (int i = 0; i < produse.size(); i++)
        {
            produse[i].afisare();
        }
        cout << "Comenzi: " << endl;
        for (int i = 0; i < comenzi.size(); i++)
        {
            comenzi[i].afisare();
        }
    }

    void adaugaAngajat(Angajat angajat)
    {
        angajati.push_back(angajat);  // Adăugăm direct obiectul în vector
    }

    void adaugaProdus(Produs produs)
    {
        produse.push_back(produs);  // Adăugăm direct obiectul în vector
    }

    void adaugaComanda(Comanda comanda)
    {
        comenzi.push_back(comanda);  // Adăugăm direct obiectul în vector
    }

    void stergeAngajat(string nume)
    {
        for (int i = 0; i < angajati.size(); i++)
        {
            if (angajati[i].getNume() == nume)
            {
                angajati.erase(angajati.begin() + i);
                return;
            }
        }
    }

    void stergeProdus(string nume)
    {
        for (int i = 0; i < produse.size(); i++)
        {
            if (produse[i].getNume() == nume)
            {
                produse.erase(produse.begin() + i);
                return;
            }
        }
    }

    void setPreturi(map<string, double> preturi)
    {
        this->preturi = preturi;
    }

    map<string, double>&getPreturi()
    {
        return preturi;
    }
};
