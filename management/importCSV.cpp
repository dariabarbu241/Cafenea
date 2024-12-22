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
        string nume, categorie, pretStr;

        getline(ss, nume, ',');
        getline(ss, categorie, ',');
        getline(ss, pretStr, ',');

        double pret = 0.0;
        try
        {
            pret = stod(pretStr);
        }
        catch (const std::invalid_argument &e)
        {
            cout << "Eroare: " << e.what() << ". Valoarea primită: " << pretStr << endl;
        }

        cafenea.getPreturi()[nume] = pret; // Adaugă prețul în map

        // Folosim factory
        try
        {
            Produs produs = *ProdusFactory::creeazaProdus(categorie, nume, pret);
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

        // Citește numele clientului
        getline(ss, numeClient, ',');

        // Vector de produse pentru fiecare comandă
        vector<Produs> produse;

        // Citește produsele
        string produsNume;
        while (getline(ss, produsNume, ','))
        {
            // Exemplu de logică: determină categoria pe baza numelui produsului (se poate extinde)
            string categorie;
            if (produsNume.find("Cafea") != string::npos)
            {
                categorie = "Cafea";
            }
            else if (produsNume.find("Ceai") != string::npos)
            {
                categorie = "Ceai";
            }
            else if (produsNume.find("Prajitura") != string::npos || produsNume.find("Briosa") != string::npos)
            {
                categorie = "Desert";
            }
            else
            {
                categorie = "Snack"; // Default, ajustabil
            }

            double pret = 0.0;
            if (cafenea.getPreturi().find(produsNume) != cafenea.getPreturi().end())
            {
                pret = cafenea.getPreturi()[produsNume]; // Pret specific pentru produs
            }

            try
            {   
                // Folosim factory pentru a crea produsul
                Produs produs = *ProdusFactory::creeazaProdus(categorie, produsNume, pret);
                produse.push_back(produs); // Adăugăm produsul direct în vector
            }
            catch (const invalid_argument &e)
            {
                cout << "Eroare: " << e.what() << endl;
            }
        }

        // Creez comanda folosind numele clientului și vectorul de produse
        Comanda comanda(numeClient, produse);
        comenzi.push_back(comanda); // Adăugăm comanda în vector
    }

    file.close();
    cafenea.setComenzi(comenzi); // Adăugăm comenzile în cafenea
}
