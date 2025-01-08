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

void adaugaComanda(Cafenea &cafenea);
void calculareProfit(Cafenea &cafenea);
void afisareClientiFideli(Cafenea &cafenea);

void gestionareComenzi(Cafenea &cafenea)
{
    int optiuneComanda;

    cout << "1. Adaugare comanda" << endl;
    cout << "2. Calculare profit dintr-o anumita zi" << endl;
    cout << "3. Afisare clienti fideli" << endl;
    cout << "4. Inapoi" << endl;

    cout << "Optiunea dvs: ";
    cin >> optiuneComanda;

    switch (optiuneComanda)
    {
    case 1:
        adaugaComanda(cafenea);
        break;
    case 2:
        calculareProfit(cafenea);
        break;
    case 3:
        afisareClientiFideli(cafenea);
        break;
    case 4:
        cout << "Inapoi la meniul principal." << endl;
        break;
    }
}

void adaugaComanda(Cafenea &cafenea)
{
    string numeClient;
    cout << "Introduceti numele clientului: ";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    getline(cin, numeClient);

    map<string, int> &nrComenzi = cafenea.getNrComenzi(); //referinta la map ul nrComenzi

    if (nrComenzi.find(numeClient) != nrComenzi.end())
    {
        nrComenzi[numeClient]++; // crestem nr de comenzi
    }
    else
    {
        nrComenzi[numeClient] = 1; // e prima comanda a unui client nou
    }

    vector<string> produseComandate;
    vector<Produs> produse = cafenea.getProduse(); // stocul de produse din cafenea
    string produs;
    char raspuns;
    bool comandaValida = true;

    do
    {
        cout << "Introduceti numele produsului dorit: ";
        getline(cin, produs);

        auto gasit = find_if(produse.begin(), produse.end(),
                          [&produs](Produs &p)
                          { return p.getNume() == produs; });

        if (gasit == produse.end() || gasit->getCantitate() <= 0)
        {
            cout << "Produsul " << produs << " nu exista sau nu este pe stoc!" << endl;
            comandaValida = false;
        }
        else
        {
            produseComandate.push_back(produs);
        }

        cout << "Doriti sa adaugati alt produs? (d/n): ";
        cin >> raspuns;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');//goleste bufferul
    } while (raspuns == 'd' || raspuns == 'D');

    if (!comandaValida || produseComandate.empty())
    {
        cout << "Comanda nereusita din cauza produselor lipsa." << endl;
        return;
    }

    vector<Produs> produseComandateObj; // vector de produse comandate

    auto now = chrono::system_clock::now();
    auto time = chrono::system_clock::to_time_t(now);

    // convertim data in string
    stringstream ss;
    ss << put_time(localtime(&time), "%Y-%m-%d");
    string dataComanda = ss.str();

    ostringstream comandaString;//adaug comanda in fisierul csv
    comandaString << numeClient << "," << dataComanda << ",";

    for (size_t i = 0; i < produseComandate.size(); ++i)
    {
        const auto &produs = produseComandate[i];
        auto gasit = find_if(produse.begin(), produse.end(),
                          [&produs](Produs &p)
                          { return p.getNume() == produs; });

        if (gasit != produse.end())
        {
            gasit->setCantitate(gasit->getCantitate() - 1); // scad 1 din stoc
            produseComandateObj.push_back(*gasit);
            cafenea.getStoc()[produs] = gasit->getCantitate(); // actualizez stocul

            comandaString << produs; // adauga produsul in comanda

            if (i != produseComandate.size() - 1)
            {                         // daca nu e ultimul produs
                comandaString << ","; // pun virgula doar intre produse
            }
        }
    }

    // cream comanda
    Comanda comanda = Comanda(numeClient, dataComanda, produseComandateObj);

    ofstream file(cafenea.getOras() + "/" + cafenea.getOras() + "_comenzi.csv", ios::app); // adaug in fisier
    if (file.is_open())
    {
        file << "\n"
             << comandaString.str();
        file.close();
        cout << "Comanda a fost plasata cu succes" << endl;
        if(cafenea.getNrComenzi()[numeClient] > 5)
        {
            cout << numeClient << " este client fidel" << endl;
            comanda.setPretTotal(comanda.getPretTotal() / 2); //reducere de 50% pentru clientii fideli
        }
        cout << "Pret total: " << comanda.getPretTotal() << " lei" << endl;
        cafenea.getProfitPeZi()[dataComanda] += comanda.getPretTotal(); // adaug la profitul pe zi
    }
    else
    {
        cout << "Eroare la salvarea comenzii in fisier!" << endl;
    }
}

void calculareProfit(Cafenea &cafenea)
{
    string data;
    cout << "Introduceti data pentru care doriti sa calculati profitul (YYYY-MM-DD): ";
    cin >> data;

    if (cafenea.getProfitPeZi().find(data) != cafenea.getProfitPeZi().end())
    {
        cout << "Profitul din data de " << data << " este: " << cafenea.getProfitPeZi()[data] << " lei." << endl;
    }
    else
    {
        cout << "Nu exista date pentru aceasta zi." << endl;
    }
}

void afisareClientiFideli(Cafenea &cafenea)
{
    for (auto const &x : cafenea.getNrComenzi())
    {
        if (x.second > 5)
        {
            cout << x.first << " este client fidel" << endl;
        }
    }
}