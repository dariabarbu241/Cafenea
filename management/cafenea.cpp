#include <iostream>
#include <string>
#include "../angajati/angajat.cpp"
#include "../produse/produs.cpp"
#include "comanda.cpp"
#include "../management/eveniment.cpp"
#include <map>
#include <sstream>
#include <vector>
using namespace std;

class Cafenea
{
private:
    string oras;
    vector<Angajat> angajati;  // vector de angajati
    vector<Produs> produse;    // vector de produse
    vector<Comanda> comenzi;   // vector de comenzi
    map<string, double> preturi;
    map<string, int> stoc;
    map<string, double> profitPeZi;
    map<string, int> nrComenzi;
    map<string, Eveniment> evenimente;
public:
    Cafenea() {
        
    }
    Cafenea(string oras)
    {
        this->oras = oras;  //atribui orașul primit ca parametru
    }

    void setAngajati(vector<Angajat> angajati)
    {
        this->angajati = angajati;
    }

    void setProduse(vector<Produs> produse)
    {
        this->produse = produse;
    }

    vector<Produs>&getProduse()
    {
        return produse;
    }
    void setComenzi(vector<Comanda> comenzi)
    {
        this->comenzi = comenzi;
    }

    vector<Comanda>&getComenzi()
    {
        return comenzi;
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
        angajati.push_back(angajat);  // adaug in vector
    }

    void adaugaProdus(Produs produs)
    {
        produse.push_back(produs);  // adaug in vector
    }

    void adaugaComanda(Comanda comanda)
    {
        comenzi.push_back(comanda);  // adaug in vector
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
        stoc.erase(nume);
    }

    void afisareProfitPeZi()
    {
        for (auto const& x : profitPeZi)
        {
            cout << "Data: " << x.first << " Profit: " << x.second << endl;
        }
    }

    void setNrComenzi(map<string, int> nrComenzi)
    {
        this->nrComenzi = nrComenzi;
    }

    void setPreturi(map<string, double> preturi)
    {
        this->preturi = preturi;
    }

    void setStoc(map<string, int> stoc)
    {
        this->stoc = stoc;
    } 

    void setProfitPeZi(map<string, double> profitPeZi)
    {
        this->profitPeZi = profitPeZi;
    }  

    map<string, double>&getPreturi()
    {
        return preturi;
    }

    map<string, int>&getStoc()
    {
        return stoc;
    }

    map<string, double>&getProfitPeZi()
    {
        return profitPeZi;
    }

    map<string, int>&getNrComenzi()
    {
        return nrComenzi;
    }

    string getOras()
    {
        return oras;
    }
    vector<Angajat>&getAngajati()
    {
        return angajati;
    }
    Angajat findAngajat(string nume)
    {
        for (int i = 0; i < angajati.size(); i++)
        {
            if (angajati[i].getNume() == nume)
            {
                return angajati[i];
            }
        }
        throw invalid_argument("Angajatul nu exista!");
    }

    map<string, Eveniment>&getEvenimente()
    {
        return evenimente;
    }
};
