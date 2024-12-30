#include <iostream>
#include <string>
using namespace std;

class Snack: public Produs{
    private:
        bool vegan; //daca este vegan sau nu
    public:
        Snack(string nume, string tip, double pret, int cantitate): Produs(nume, "Ceai", pret, cantitate)
        {
            this->vegan = vegan;
        }
        void setvegan(bool vegan)
        {
            this->vegan = vegan;
        }
        bool getvegan()
        {
            return vegan;
        }
};