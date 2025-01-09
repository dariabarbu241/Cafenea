#include <iostream>
#include <string>
#include <fstream>
#include <vector>
#include <algorithm>
#include <limits>
#include <chrono>
#include <iomanip>
#include "management/importCSV.cpp"

using namespace std;

void adaugaProdus(Cafenea &cafenea, const string &nume);
void stergeProdus(Cafenea &cafenea, const string &nume);
void verificCantitateProdus(Cafenea &cafenea, const string &nume);

// Functie pentru gestionarea produselor
void gestionareProduse(Cafenea &cafenea)
{
    int optiuneProdus;
    string nume;
    cout << "Introduceti numele produsului: ";
    cin.ignore(numeric_limits<streamsize>::max(), '\n'); // curata buffer-ul
    getline(cin, nume);

    cout << "1. Adaugare produs" << endl;
    cout << "2. Stergere produs" << endl;
    cout << "3. Verificare cantitate produs" << endl;
    cout << "4. Inapoi" << endl;

    cout << "Optiunea dvs: ";
    cin >> optiuneProdus;

    switch (optiuneProdus)
    {
    case 1:
        adaugaProdus(cafenea, nume); // adauga produs
        break;
    case 2:
        stergeProdus(cafenea, nume); // sterge produs
        break;
    case 3:
        verificCantitateProdus(cafenea, nume); // verifica cantitatea
        break;
    case 4:
        cout << "Inapoi la meniul principal." << endl;
        break;
    default:
        cout << "Optiune invalida!" << endl; // optiune invalida
        break;
    }
}

// Adauga un produs in cafenea
void adaugaProdus(Cafenea &cafenea, const string &nume)
{
    if (cafenea.getStoc().find(nume) != cafenea.getStoc().end()) // daca produsul exista deja
    {
        cout << "Produsul exista deja!" << endl;
    }
    else
    {
        string categorie;
        cout << "Introduceti categoria produsului: ";
        cin >> categorie;
        double pret;
        cout << "Introduceti pretul produsului: ";
        cin >> pret;
        int cantitate;
        cout << "Introduceti cantitatea produsului: ";
        cin >> cantitate;

        cafenea.getPreturi()[nume] = pret; // seteaza pretul
        cafenea.getStoc()[nume] = cantitate; // seteaza cantitatea

        try
        {
            Produs produs = *ProdusFactory::creeazaProdus(categorie, nume, pret, cantitate); // creeaza produs
            cafenea.adaugaProdus(produs); // adauga produs in cafenea
            cout << "Produs adaugat cu succes!" << endl;
        }
        catch (const invalid_argument &e) 
        {
            cout << "Eroare la crearea produsului: " << e.what() << endl;
        }
    }
}

// Sterge un produs din cafenea
void stergeProdus(Cafenea &cafenea, const string &nume)
{
    if (cafenea.getStoc().find(nume) == cafenea.getStoc().end()) // daca produsul nu exista
    {
        cout << "Produsul nu exista!" << endl;
    }
    else
    {
        cafenea.stergeProdus(nume); // sterge produsul
        cout << "Produs sters cu succes!" << endl;
    }
}

// Verifica cantitatea unui produs
void verificCantitateProdus(Cafenea &cafenea, const string &nume)
{
    if (cafenea.getStoc().find(nume) == cafenea.getStoc().end()) // daca produsul nu exista
    {
        cout << "Produsul nu exista!" << endl;
    }
    else
    {
        cout << "Cantitatea produsului " << nume << " este: " << cafenea.getStoc()[nume] << "." << endl; // afiseaza cantitatea
    }
    return;
}
