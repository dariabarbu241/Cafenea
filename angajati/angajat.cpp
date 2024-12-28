#include <iostream>
#include <string>
using namespace std;

class Angajat
{
private://am folosit incapsulare(fiecare clasa are acces doar la parametrii sai particulari)
    string nume;
    string functie;
    double salariu;
    string data;
    string ora_inceput, ora_sfarsit;

public:
    Angajat(string nume, string functie, double salariu, string data, string ora_inceput, string ora_sfarsit)
    {
        this->nume = nume;
        this->functie = functie;
        this->salariu = salariu;
        this->data = data;
        this->ora_inceput = ora_inceput;
        this->ora_sfarsit = ora_sfarsit;
    }
    void afisare()
    {
        cout << "Nume: " << nume << endl;
        cout << "Functie: " << functie << endl;
        cout << "Salariu/ora: " << salariu << endl;
        cout << "Data turei: " << data << endl;
        cout << "Ora inceput: " << ora_inceput << endl;
        cout << "Ora sfarsit: " << ora_sfarsit << endl;
    }

    void setData(string data)
    {
        this->data = data;
    }
    string getData()
    {
        return data;
    }
    void setNume(string nume)//am folosit incapsulare(folosesc setter si getter pentru a accesa parametrii privati)
    {
        this->nume = nume;
    }
    void setFunctie(string functie)
    {
        this->functie = functie;
    }
    void setSalariu(double salariu)
    {
        this->salariu = salariu;
    }
    void setOraInceput(string ora_inceput)
    {
        this->ora_inceput = ora_inceput;
    }
    void setOraSfarsit(string ora_sfarsit)
    {
        this->ora_sfarsit = ora_sfarsit;
    }
    string getNume()
    {
        return nume;
    }
    string getFunctie()
    {
        return functie;
    }
    double getSalariu()
    {
        return salariu;
    }
    string getOraInceput()
    {
        return ora_inceput;
    }
    string getOraSfarsit()
    {
        return ora_sfarsit;
    }
    
};