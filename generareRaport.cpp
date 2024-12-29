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

double calculeazaSalariiZilnice(Cafenea &cafenea, string data)
{
    double totalSalarii = 0;
    for (auto angajat : cafenea.getAngajati())
    {   
        if (angajat.getData() == data)
            totalSalarii += angajat.getSalariu() * (stod(angajat.getOraSfarsit()) - stod(angajat.getOraInceput()));
    }
    return totalSalarii;
}

void generareRaport(Cafenea &cafenea)
{
    cout << "Introduceti data pentru care doriti sa generati raportul (YYYY-MM-DD): ";
    string data;
    cin >> data;
    cout<< "Raportul pentru data de " << data << " este: " << endl;
    double venituri = 0;
    Eveniment *eveniment = nullptr;
    for (auto ev : cafenea.getEvenimente())
    {
        if (ev.second.getDataEveniment() == data)
        {
            eveniment = &ev.second;
        }
    }
    if (eveniment == nullptr)
    {
        cout << "Nu au avut loc evenimente in aceasta zi.\n";
    } else {
        venituri = eveniment->getnrParticipanti() * eveniment->getPretBilet() - eveniment->getCosturi();
        cout << "Venituri din eveniment (" << eveniment->getNumeEveniment() << "): " 
        << fixed << setprecision(2) << venituri << " RON\n";
    }

    double venituriTotale = venituri + cafenea.getProfitPeZi()[data];
    cout << "Total venituri: " << fixed << setprecision(2) << venituri + cafenea.getProfitPeZi()[data] << " RON\n\n";

    double salariiAngajati = calculeazaSalariiZilnice(cafenea, data);
    cout << "Salarii angajati: " << fixed << setprecision(2) << salariiAngajati << " RON\n";

    double profit = venituriTotale - salariiAngajati;
    cout << "Profit: " << fixed << setprecision(2) << profit << " RON\n\n";
}