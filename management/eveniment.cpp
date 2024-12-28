#include <iostream>
#include <string>
#include <vector>

using namespace std;

class Eveniment
{
    private:
    string numeEveniment;
    string dataEveniment;
    string numeInvitat;
    double costuri = 0;
    double pretBilet = 0;
    int nrParticipanti = 0;
    double profit = 0;
    public:
    Eveniment(string numeEveniment, string dataEveniment, int nrParticipanti, string numeInvitat, double pretBilet, double costuri)
    {
        this->numeEveniment = numeEveniment;
        this->dataEveniment = dataEveniment;
        this->numeInvitat = numeInvitat;
        this->pretBilet = pretBilet;
        this->nrParticipanti = nrParticipanti;
        this->costuri = costuri;
    }
    Eveniment()
    {
    }

    void afisare()
    {
        cout << "Nume eveniment: " << numeEveniment << endl;
        cout << "Data eveniment: " << dataEveniment << endl;
        cout << "Nume invitat: " << numeInvitat << endl;
        cout << "Pret bilet: " << pretBilet << endl;
        cout << "Numar locuri: " << nrParticipanti << endl;
    }

    string getNumeEveniment()
    {
        return numeEveniment;
    }

    string getDataEveniment()
    {
        return dataEveniment;
    }

    string getNumeInvitat()
    {
        return numeInvitat;
    }

    double getPretBilet()
    {
        return pretBilet;
    }

    int getnrParticipanti()
    {
        return nrParticipanti;
    }

    void setCosturi(double costuri)
    {
        this->costuri = costuri;
    }

    double getCosturi()
    {
        return costuri;
    }

    void setProfit(double profit)
    {
        this->profit = profit;
    }

    double getProfit()
    {
        return profit;
    }

    void setPretBilet(double pretBilet)
    {
        this->pretBilet = pretBilet;
    }

    void setnrParticipanti(int nrParticipanti)
    {
        this->nrParticipanti = nrParticipanti;
    }

    void setNumeEveniment(string numeEveniment)
    {
        this->numeEveniment = numeEveniment;
    }

    void setDataEveniment(string dataEveniment)
    {
        this->dataEveniment = dataEveniment;
    }

    void setNumeInvitat(string numeInvitat)
    {
        this->numeInvitat = numeInvitat;
    }


};