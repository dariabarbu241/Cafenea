#include <iostream>
#include <string>
#include <fstream>
#include <vector>
#include <algorithm>
#include <limits>
#include <chrono>
#include <iomanip>

#include "gestionareAngajati.cpp"
#include "gestionareProduse.cpp"
#include "gestionareComenzi.cpp"
#include "gestionareEvenimente.cpp"
#include "generareRaport.cpp"

using namespace std;

// afiseaza meniul principal pentru selectarea orasului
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

// importeaza datele (fisiere in limba romana)
void importDateCafeneaRo(const string &oras, Cafenea &cafenea) {
    string angajatiFile = oras + "/" + oras + "_angajati.csv"; // Ex: Bucuresti/Bucuresti_angajati.csv
    string produseFile = oras + "/" + oras + "_produse.csv";
    string comenziFile = oras + "/" + oras + "_comenzi.csv";
    string evenimenteFile = oras + "/" + oras + "_evenimente.csv";

    importAngajati(cafenea, angajatiFile); // Importeaza angajatii
    importProduse(cafenea, produseFile); // Importeaza produsele
    importComenzi(cafenea, comenziFile); // Importeaza comenzile
    importEvenimente(cafenea, evenimenteFile); // Importeaza evenimentele
}

// importeaza datele (fisiere in limba engleza)
void importDateCafeneaEng(const string &oras, Cafenea &cafenea) {
    string angajatiFile = oras + "/" + oras + "_employees.csv";
    string produseFile = oras + "/" + oras + "_products.csv";
    string comenziFile = oras + "/" + oras + "_orders.csv";
    string evenimenteFile = oras + "/" + oras + "_events.csv";

    importAngajati(cafenea, angajatiFile);
    importProduse(cafenea, produseFile);
    importComenzi(cafenea, comenziFile);
    importEvenimente(cafenea, evenimenteFile);
}

int main()
{
    // creeaza lista de cafenele
    vector<Cafenea> cafenele(5);
    cafenele[0] = Cafenea("Bucuresti");
    cafenele[1] = Cafenea("Cluj-Napoca");
    cafenele[2] = Cafenea("Iasi");
    cafenele[3] = Cafenea("Timisoara");
    cafenele[4] = Cafenea("Brasov");

    // afiseaza meniul pentru alegerea orasului
    afiseazaMeniuPrincipal(cafenele);

    int optiuneOras;
    cin >> optiuneOras;

    // verifica validitatea orasului ales
    if (optiuneOras < 0 || optiuneOras >= cafenele.size())
    {
        cout << "Optiune invalida pentru oras!" << endl;
        return 0;
    }

    Cafenea &cafeneaSelectata = cafenele[optiuneOras];

    // selecteaza limba
    string limba;
    cout << "Selectati limba: (ro/eng)" << endl;
    cout << "Optiunea dvs: ";
    cin >> limba;
    if (limba == "ro") {
        importDateCafeneaRo(cafeneaSelectata.getOras(), cafeneaSelectata); // Import date in romana
    } else if (limba == "eng") {
        importDateCafeneaEng(cafeneaSelectata.getOras(), cafeneaSelectata); // Import date in engleza
    } else {
        cout << "Limba selectata nu este disponibila!" << endl;
        return 0;
    }

    // meniu principal al cafenelei
    while (true)
    {
        int optiuneInfo;
        cout << "Ati selectat cafeneaua din " << cafeneaSelectata.getOras()
             << ". Ce informatii v-ar interesa?" << endl;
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
            gestionareAngajati(cafeneaSelectata); // Gestionare angajati
            break;
        case 2:
            gestionareProduse(cafeneaSelectata); // Gestionare produse
            break;
        case 3:
            gestionareComenzi(cafeneaSelectata); // Gestionare comenzi
            break;
        case 4:
            gestionareEvenimente(cafeneaSelectata); // Gestionare evenimente
            break;
        case 5:
            generareRaport(cafeneaSelectata); // Generare raport
            break;
        case 6:
            cout << "La revedere!" << endl; // Iesire din program
            return 0;
            break;
        default:
            cout << "Optiune invalida in meniul principal!" << endl;
            break;
        }
    }
    return 0;
}
