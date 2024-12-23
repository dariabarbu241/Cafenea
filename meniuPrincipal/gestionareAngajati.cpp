#include <iostream>
#include <string>
#include <fstream>
#include <vector>
#include <algorithm>
#include <limits>
#include "../angajati/angajat.cpp"
#include "../angajati/factoryAngajati.cpp"
#include "../produse/produs.cpp"
#include "../management/cafenea.cpp"
using namespace std;

// Check if an employee exists (const correct)
bool angajatExista(const vector<Angajat> &angajati, const string &nume)
{
    return std::find_if(angajati.begin(), angajati.end(),
                        [&nume](Angajat &angajat)
                        {
                            return angajat.getNume() == nume;
                        }) != angajati.end();
}

// Employee management functions
void gestionareAngajati(Cafenea &cafenea)
{
    int optiuneAngajat;
    string nume;
    cout << "Introduceti numele angajatului: ";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    getline(cin, nume);

    cout << "1. Adaugare angajat" << endl;
    cout << "2. Stergere angajat" << endl;
    cout << "3. Salariu angajat" << endl;
    cout << "4. Functie angajat" << endl;
    cout << "5. Program angajat" << endl;
    cout << "6. Inapoi" << endl;

    cout << "Optiunea dvs: ";
    cin >> optiuneAngajat;

    switch (optiuneAngajat)
    {
    case 1:
        adaugaAngajat(cafenea, nume);
        break;
    case 2:
        stergeAngajat(cafenea, nume);
        break;
    case 3:
        afiseazaSalariuAngajat(cafenea, nume);
        break;
    case 4:
        afiseazaFunctieAngajat(cafenea, nume);
        break;
    case 5:
        afiseazaProgramAngajat(cafenea, nume);
        break;
    case 6:
        cout << "Inapoi la meniul principal." << endl;
        break;
    default:
        cout << "Optiune invalida!" << endl;
        break;
    }
}

// Adaugare angajat
void adaugaAngajat(Cafenea &cafenea, const string &nume)
{
    if (angajatExista(cafenea.getAngajati(), nume))
    {
        cout << "Angajatul exista deja!" << endl;
    }
    else
    {
        string functie, ora_inceput, ora_sfarsit;
        cout << "Introduceti functia angajatului: ";
        cin >> functie;
        cout << "Introduceti ora de inceput a programului: ";
        cin >> ora_inceput;
        cout << "Introduceti ora de sfarsit a programului: ";
        cin >> ora_sfarsit;

        Angajat angajat = *AngajatFactory::creeazaAngajat(nume, functie, ora_inceput, ora_sfarsit);
        cafenea.adaugaAngajat(angajat);
        cout << "Angajat adaugat cu succes!" << endl;
    }
}

// Stergere angajat
void stergeAngajat(Cafenea &cafenea, const string &nume)
{
    if (!angajatExista(cafenea.getAngajati(), nume))
    {
        cout << "Angajatul nu exista!" << endl;
    }
    else
    {
        cafenea.stergeAngajat(nume);
        cout << "Angajat sters cu succes!" << endl;
    }
}

// Afiseaza salariul angajatului
void afiseazaSalariuAngajat(Cafenea &cafenea, const string &nume)
{
    if (!angajatExista(cafenea.getAngajati(), nume))
    {
        cout << "Angajatul nu exista!" << endl;
    }
    else
    {
        Angajat& angajat = cafenea.findAngajat(nume);
        cout << "Salariul angajatului " << nume << " este: " << angajat.getSalariu() << " lei." << endl;
    }
}

// Afiseaza functia angajatului
void afiseazaFunctieAngajat(Cafenea &cafenea, const string &nume)
{
    if (!angajatExista(cafenea.getAngajati(), nume))
    {
        cout << "Angajatul nu exista!" << endl;
    }
    else
    {
        Angajat& angajat = cafenea.findAngajat(nume);
        cout << "Functia angajatului " << nume << " este: " << angajat.getFunctie() << "." << endl;
    }
}

// Afiseaza programul angajatului
void afiseazaProgramAngajat(Cafenea &cafenea, const string &nume)
{
    if (!angajatExista(cafenea.getAngajati(), nume))
    {
        cout << "Angajatul nu exista!" << endl;
    }
    else
    {
        Angajat& angajat = cafenea.findAngajat(nume);
        cout << "Programul angajatului " << nume << " este de la "
             << angajat.getOraInceput() << " la " << angajat.getOraSfarsit() << "." << endl;
    }
}
