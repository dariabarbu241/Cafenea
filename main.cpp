#include <iostream>
#include <string>
#include <fstream>
#include <vector>
#include <algorithm>
#include <limits>
#include "management/importCSV.cpp"
using namespace std;

void adaugaAngajat(Cafenea &cafenea, const string &nume);
void stergeAngajat(Cafenea &cafenea, const string &nume);
void afiseazaSalariuAngajat(Cafenea &cafenea, const string &nume);
void afiseazaFunctieAngajat(Cafenea &cafenea, const string &nume);
void afiseazaProgramAngajat(Cafenea &cafenea, const string &nume);

bool angajatExista(vector<Angajat> &angajati, string &nume)
{
    return std::find_if(angajati.begin(), angajati.end(),
                        [&nume](Angajat &angajat)
                        {
                            return angajat.getNume() == nume;
                        }) != angajati.end();
}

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

void adaugaAngajat(Cafenea &cafenea, const string &nume)
{
    if (angajatExista(cafenea.getAngajati(), const_cast<string &>(nume)))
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

void stergeAngajat(Cafenea &cafenea, const string &nume)
{
    if (!angajatExista(cafenea.getAngajati(), const_cast<string &>(nume)))
    {
        cout << "Angajatul nu exista!" << endl;
    }
    else
    {
        cafenea.stergeAngajat(nume);
        cout << "Angajat sters cu succes!" << endl;
    }
}

void afiseazaSalariuAngajat(Cafenea &cafenea, const string &nume)
{
    if (!angajatExista(cafenea.getAngajati(), const_cast<string &>(nume)))
    {
        cout << "Angajatul nu exista!" << endl;
    }
    else
    {
        Angajat angajat = cafenea.findAngajat(nume); // presupunem că getAngajat returnează referință
        cout << "Salariul angajatului " << nume << " este: " << angajat.getSalariu() << " lei." << endl;
    }
    return;
}

void afiseazaFunctieAngajat(Cafenea &cafenea, const string &nume)
{
    if (!angajatExista(cafenea.getAngajati(), const_cast<string &>(nume)))
    {
        cout << "Angajatul nu exista!" << endl;
    }
    else
    {
        Angajat angajat = cafenea.findAngajat(nume);
        cout << "Functia angajatului " << nume << " este: " << angajat.getFunctie() << "." << endl;
    }
    return;
}

void afiseazaProgramAngajat(Cafenea &cafenea, const string &nume)
{
    if (!angajatExista(cafenea.getAngajati(), const_cast<string &>(nume)))
    {
        cout << "Angajatul nu exista!" << endl;
    }
    else
    {
        Angajat angajat = cafenea.findAngajat(nume);
        cout << "Programul angajatului " << nume << " este de la "
             << angajat.getOraInceput() << " la " << angajat.getOraSfarsit() << "." << endl;
    }
    return;
}

// Alte funcții pentru afișarea informațiilor despre angajat (salariu, funcție, program)

// Funcție pentru meniul principal
void afiseazaMeniuPrincipal(vector<Cafenea> &cafenele)
{
    cout << "Bine ati venit la cafeneaua DariaPan!" << endl;
    cout << "Selectati orasul: " << endl;
    for (int i = 0; i < cafenele.size(); ++i)
    {
        cout << i << ". " << cafenele[i].getOras() << endl;
    }
    cout << "Optiunea dvs: ";
}

// Funcție principală pentru program
int main()
{
    vector<Cafenea> cafenele(5);
    cafenele[0] = Cafenea("Bucuresti");
    cafenele[1] = Cafenea("Cluj-Napoca");
    cafenele[2] = Cafenea("Iasi");
    cafenele[3] = Cafenea("Timisoara");
    cafenele[4] = Cafenea("Brasov");

    importAngajati(cafenele[0]);
    importProduse(cafenele[0]);
    importComenzi(cafenele[0]);

    afiseazaMeniuPrincipal(cafenele);

    int optiuneOras;
    cin >> optiuneOras;
    Cafenea &cafeneaSelectata = cafenele[optiuneOras];

    int optiuneInfo;
    cout << "Ati selectat cafeneaua din " << cafeneaSelectata.getOras() << ". Ce informatii v-ar interesa?" << endl;
    cout << "1. Gestionarea angajatilor" << endl;
    cout << "2. Stocuri si produse" << endl;
    cout << "3. Comenzi si costuri" << endl;
    cout << "4. Evenimente speciale" << endl;
    cout << "5. Raportari" << endl;
    cout << "6. Iesire" << endl;
    cout << "Optiunea dvs: ";
    cin >> optiuneInfo;

    switch (optiuneInfo)
    {
    case 1:
        gestionareAngajati(cafeneaSelectata);
        break;

    case 6:
        cout << "La revedere!" << endl;
        return 0;
    default:
        cout << "Optiune invalida in meniul principal!" << endl;
        break;
    }

    return 0;
}