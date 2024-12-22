#include <iostream>
#include <string>
using namespace std;

class Desert: public Produs{
    private:
        string temp;//desert rece sau cald
    public:
        Desert(string nume, string tip, double pret, int cantitate): Produs(nume, "Desert", pret, cantitate)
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