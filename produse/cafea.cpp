#include <iostream>
#include <string>
using namespace std;

class Cafea: public Produs
{
    private:
        string temp;//tempereatura cafelei, calda sau cu gheata
    public:
        Cafea(string nume, string tip, double pret): Produs(nume, "Cafea", pret)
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