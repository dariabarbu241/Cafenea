#include <iostream>
#include <string>
#include <vector>

using namespace std;

class Comanda
{
private:
    string numeClient;
    vector<Produs> produse;  // vector de produse
    double pretTotal = 0;
    string data;

public:
    Comanda(string numeClient, string data, vector<Produs> produse)
    {
        this->numeClient = numeClient;
        this->data = data;
        this->produse = produse;
        for (int i = 0; i < produse.size(); i++)
        {
            pretTotal += produse[i].getPret();  
        }
    }

    void afisare()
    {
        cout << "Nume client: " << numeClient << endl;
        cout << "Produse: " << endl;
        for (int i = 0; i < produse.size(); i++)
        {
            produse[i].afisare();  // Accesăm produsul direct
        }
        cout << "Pret total: " << pretTotal << endl;
        cout << "Data: " << data << endl;
    }

    string getNumeClient()
    {
        return numeClient;
    }

    vector<Produs> getProduse()  // returnam vectorul de produse direct
    {
        return produse;
    }

    void setProduse(vector<Produs> produse)  // setam vectorul de produse direct
    {
        this->produse = produse;
    }

    double getPretTotal()
    {
        return pretTotal;
    }

    void setPretTotal(double pretTotal)
    {
        this->pretTotal = pretTotal;
    }

    string getData()
    {
        return data;
    }
     
};
