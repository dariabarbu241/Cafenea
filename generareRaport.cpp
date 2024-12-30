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

    ofstream raport("raportari.txt", ios::app); // in modul append ca sa nu suprascriu
    if (!raport.is_open())
    {
        cout << "Eroare: Nu s-a putut deschide fisierul raportari.txt\n";
        return;
    }

    raport << "Raportul pentru cafenea din " << cafenea.getOras() << " din data de " << data << " este:\n";

    // eveniment din ziua respectiva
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
        raport << "Nu au avut loc evenimente in aceasta zi.\n";
    }
    else
    {
        venituri = eveniment->getnrParticipanti() * eveniment->getPretBilet() - eveniment->getCosturi();
        raport << "Eveniment: " << eveniment->getNumeEveniment() 
               << " | Venituri: " << fixed << setprecision(2) << venituri << " RON\n";
    }

    // total venituri
    double venituriTotale = venituri + cafenea.getProfitPeZi()[data];
    raport << "Total venituri: " << fixed << setprecision(2) << venituriTotale << " RON\n";
    raport << "\n";

    // angajati care au lucrat in ziua respectiva
    raport << "Angajati care au lucrat in data de " << data << ":\n";
    for (auto angajat : cafenea.getAngajati())
    {
        if (angajat.getData() == data)
        {
            raport << "- " << angajat.getNume() << " | Ore lucrate: " 
                   << stod(angajat.getOraSfarsit()) - stod(angajat.getOraInceput()) 
                   << " | Salariu per ora: " << fixed << setprecision(2) 
                   << angajat.getSalariu() << " RON\n";
        }
    }

    // comenzi din ziua respectiva
    raport << "\nComenzi inregistrate in data de " << data << ":\n";
    bool comenziGasite = false;
    for (auto comanda : cafenea.getComenzi())
    {
        if (comanda.getData() == data)
        {
            comenziGasite = true;
            string produseConcatenate;
            for (auto produs : comanda.getProduse())
            {
                produseConcatenate += produs.getNume() + ", ";
            }
            produseConcatenate.pop_back();
            produseConcatenate.pop_back();
            raport << "- Client: " << comanda.getNumeClient()
                   << " | Produse comandate: " << produseConcatenate
                   << " | Total: " << fixed << setprecision(2)
                   << comanda.getPretTotal() << " RON\n";
        }
    }
    if (!comenziGasite)
    {
        raport << "Nu au fost inregistrate comenzi in aceasta zi.\n";
    }

    // salarii platite
    double salariiAngajati = calculeazaSalariiZilnice(cafenea, data);
    raport << "\nSalarii angajati: " << fixed << setprecision(2) << salariiAngajati << " RON\n";

    // profit calculat
    double profit = venituriTotale - salariiAngajati;
    raport << "Profit: " << fixed << setprecision(2) << profit << " RON\n\n";

    raport.close();
    cout << "Raportul a fost generat si salvat in fisierul raportari.txt.\n";
}
