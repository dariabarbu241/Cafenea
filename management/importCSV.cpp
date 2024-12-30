#include <iostream>
#include <string>
#include <fstream>
#include "cafenea.cpp"
#include "../angajati/factoryAngajati.cpp"
#include "../produse/produsFactory.cpp"

#include <sstream>
#include <vector>

using namespace std;

#pragma once
void importAngajati(Cafenea &cafenea, const string &filePath)
{
    ifstream file(filePath);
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
        string nume, functie, data, ora_inceput, ora_sfarsit;

        getline(ss, nume, ',');
        getline(ss, functie, ',');
        getline(ss, data, ',');
        getline(ss, ora_inceput, ',');
        getline(ss, ora_sfarsit, ',');

        // folosesc Factory pentru a crea angajatii dupa functie
        try
        {
            Angajat angajat = *AngajatFactory::creeazaAngajat(nume, functie, data, ora_inceput, ora_sfarsit);
            angajati.push_back(angajat);
        }
        catch (const invalid_argument &e)
        {
            cout << "Eroare: " << e.what() << endl;
        }
    }

    file.close();
    cafenea.setAngajati(angajati);
}

void importProduse(Cafenea &cafenea, const string &filePath)
{
    ifstream file(filePath);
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
            cout << "Eroare: " << e.what() << ". Valoarea primita: " << pretStr << endl;
        }

        cafenea.getPreturi()[nume] = pret;   // adaug prețul în map
        cafenea.getStoc()[nume] = cantitate; // adaug cantitatea în map

        // Folosim factory
        try
        {
            Produs produs = *ProdusFactory::creeazaProdus(categorie, nume, pret, cantitate);
            produse.push_back(produs);
        }
        catch (const invalid_argument &e)
        {
            cout << "Eroare la crearea produsului: " << e.what() << endl;
        }
    }

    file.close();
    cafenea.setProduse(produse);
}

void importComenzi(Cafenea &cafenea, const string &filePath)
{
    ifstream file(filePath);
    string line;

    if (!file.is_open())
    {
        cout << "Nu am putut deschide fisierul!" << endl;
        return;
    }

    vector<Comanda> comenzi; // vector pentru a stoca comenzile

    while (getline(file, line))
    {
        stringstream ss(line);
        string numeClient;
        string data;

        getline(ss, numeClient, ',');
        getline(ss, data, ',');

        // vector de produse pentru fiecare comandă
        vector<Produs> produse;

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
            else if ((produs.find("Desert") >= 0 && produs.find("Desert") < produs.size()))
            {
                categorie = "Desert";
            }
            else
            {
                categorie = "Snack";
            }

            double pret = 0.0;
            if (cafenea.getPreturi().find(produs) != cafenea.getPreturi().end())
            {
                pret = cafenea.getPreturi()[produs]; // pret specific pentru produs
            }

            int cantitate = 0;
            if (cafenea.getStoc().find(produs) != cafenea.getStoc().end())
            {
                cantitate = cafenea.getStoc()[produs]; // cantitate specifica pentru produs
            }

            try
            {
                // folosesc factory pentru a crea produsul
                Produs p = *ProdusFactory::creeazaProdus(categorie, produs, pret, cantitate);
                produse.push_back(p);
            }
            catch (const invalid_argument &e)
            {
                cout << "Eroare: " << e.what() << endl;
            }
        }

        // creez comanda folosind numele clientului și vectorul de produse
        Comanda comanda(numeClient, data, produse);
        double pretTotal = comanda.getPretTotal();

        cafenea.getNrComenzi()[numeClient]++;
        if (cafenea.getNrComenzi()[numeClient] > 5)
        {
            pretTotal = pretTotal / 2; // reducere de 50% pentru clientii fideli
        }

        cafenea.getProfitPeZi()[data] += pretTotal; // adaug la profitul pe zi
        comenzi.push_back(comanda);                 // adaug comanda in vector
    }

    file.close();
    cafenea.setComenzi(comenzi); // adaug comenzile in cafenea
}

void importEvenimente(Cafenea &cafenea, const string &filePath)
{
    ifstream file(filePath);
    string line;

    if (!file.is_open())
    {
        cout << "Nu am putut deschide fisierul!" << endl;
        return;
    }

    while (getline(file, line))
    {
        stringstream ss(line);
        string numeEveniment, data, nrParticipantiStr, invitatiSpeciali, costuriStr, pretBiletStr;

        getline(ss, numeEveniment, ',');
        getline(ss, data, ',');
        getline(ss, nrParticipantiStr, ',');
        getline(ss, invitatiSpeciali, ',');
        getline(ss, costuriStr, ',');
        getline(ss, pretBiletStr, ',');

        int nrParticipanti = stoi(nrParticipantiStr);
        double costuri = stod(costuriStr);
        double pretBilet = stod(pretBiletStr);

        Eveniment eveniment(numeEveniment, data, nrParticipanti, invitatiSpeciali, costuri, pretBilet);
        // adaugam evenimentul in map
        cafenea.getEvenimente()[numeEveniment] = eveniment;
    }

    file.close();
}
