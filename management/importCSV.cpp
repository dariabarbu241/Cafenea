#include <iostream>
#include <string>
#include <fstream>
#include "cafenea.cpp"
#include "../angajati/factoryAngajati.cpp"
#include "../produse/produsFactory.cpp"

#include <sstream>
#include <vector>

using namespace std;

void importAngajati(Cafenea &cafenea)
{
    ifstream file("angajati.csv");
    string line;
    vector<Angajat> angajati; // vector pentru a stoca angajatii

    if (!file.is_open())
    {
        cout << "Nu am putut deschide fisierul!" << endl;
        return;
    }

    while (getline(file, line))
    {
        stringstream ss(line);
        string nume, functie, ora_inceput, ora_sfarsit;

        // Citirea fiecarui camp din linia CSV
        getline(ss, nume, ',');
        getline(ss, functie, ',');
        getline(ss, ora_inceput, ',');
        getline(ss, ora_sfarsit, ',');

        // Folosirea Factory pentru a crea angajatul în funcție de funcție
        try
        {
            Angajat angajat = *AngajatFactory::creeazaAngajat(nume, functie, ora_inceput, ora_sfarsit);
            angajati.push_back(angajat); // Adăugăm angajatul direct în vector
        }
        catch (const invalid_argument &e)
        {
            cout << "Eroare: " << e.what() << endl;
        }
    }

    file.close();
    cafenea.setAngajati(angajati); // Adăugăm angajații în cafenea
}

void importProduse(Cafenea &cafenea)
{
    ifstream file("produse.csv");
    string line;
    vector<Produs> produse; // vector pentru a stoca produse

    if (!file.is_open())
    {
        cout << "Nu am putut deschide fisierul!" << endl;
        return;
    }

    while (getline(file, line))
    {
        stringstream ss(line);
        string nume, categorie, pretStr, cantitateStr;

        getline(ss, nume, ',');
        getline(ss, categorie, ',');
        getline(ss, pretStr, ',');
        getline(ss, cantitateStr, ',');

        double pret = 0.0;
        int cantitate = 0;
        try
        {
            pret = stod(pretStr);
            cantitate = stoi(cantitateStr);
        }
        catch (const std::invalid_argument &e)
        {
            cout << "Eroare: " << e.what() << ". Valoarea primită: " << pretStr << endl;
        }

        cafenea.getPreturi()[nume] = pret;   // Adaugă prețul în map
        cafenea.getStoc()[nume] = cantitate; // Adaugă cantitatea în map

        // Folosim factory
        try
        {
            Produs produs = *ProdusFactory::creeazaProdus(categorie, nume, pret, cantitate);
            produse.push_back(produs); // Adăugăm produsul direct în vector
        }
        catch (const invalid_argument &e)
        {
            cout << "Eroare la crearea produsului: " << e.what() << endl;
        }
    }

    file.close();
    cafenea.setProduse(produse); // Adăugăm produsele în cafenea
}

void importComenzi(Cafenea &cafenea)
{
    ifstream file("comenzi.csv");
    string line;

    if (!file.is_open())
    {
        cout << "Nu am putut deschide fisierul!" << endl;
        return;
    }

    vector<Comanda> comenzi; // Vector pentru a stoca comenzile

    while (getline(file, line))
    {
        stringstream ss(line);
        string numeClient;
        string data;

        // Citește numele clientului
        getline(ss, numeClient, ',');
        getline(ss, data, ',');

        // Vector de produse pentru fiecare comandă
        vector<Produs> produse;

        // Citește produsele
        string produs;
        while (getline(ss, produs, ','))
        {
            string categorie;
            if (produs.find("Cafea") >= 0 && produs.find("Cafea") < produs.size())
            {
                categorie = "Cafea";
            }
            else if (produs.find("Ceai") >= 0 && produs.find("Ceai") < produs.size())
            {
                categorie = "Ceai";
            }
            else if ((produs.find("Prajitura") >= 0 && produs.find("Prajitura") < produs.size()) ||
                     (produs.find("Briosa") >= 0 && produs.find("Briosa") < produs.size()))
            {
                categorie = "Desert";
            }
            else
            {
                categorie = "Snack"; // Default, ajustabil
            }

            double pret = 0.0;
            if (cafenea.getPreturi().find(produs) != cafenea.getPreturi().end())
            {
                pret = cafenea.getPreturi()[produs]; // pret specific pentru produs
            }

            int cantitate = 0;
            if (cafenea.getStoc().find(produs) != cafenea.getStoc().end())
            {
                cantitate = cafenea.getStoc()[produs]; // aantitate specifica pentru produs
            }

            try
            {
                // Folosim factory pentru a crea produsul
                Produs p = *ProdusFactory::creeazaProdus(categorie, produs, pret, cantitate);
                produse.push_back(p); // Adăugăm produsul direct în vector
            }
            catch (const invalid_argument &e)
            {
                cout << "Eroare: " << e.what() << endl;
            }
        }

        // Creez comanda folosind numele clientului și vectorul de produse
        Comanda comanda(numeClient, data, produse);
        double pretTotal = comanda.getPretTotal();
        if (pretTotal > 0)
        {
            cafenea.getProfitPeZi()[data] += pretTotal; // adaug la profitul pe zi
        }
        comenzi.push_back(comanda); // adaug comanda in vector
    }

    file.close();
    cafenea.setComenzi(comenzi); // Adăugăm comenzile în cafenea
}
