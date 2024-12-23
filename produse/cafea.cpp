#include <iostream>
#include <string>
#include "produs.cpp"
using namespace std;

class Cafea: public Produs
{
    private:
        string temp;//tempereatura cafelei, calda sau cu gheata
    public:
        Cafea(string nume, string tip, double pret, int cantitate): Produs(nume, "Cafea", pret, cantitate)
        {
            this->temp = temp;
        }
        void setTemp(string temp)
        {
            this->temp = temp;
        }
        string getTemp()
        {
            return temp;
        }
};