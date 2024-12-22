#include <iostream>
#include <string>
using namespace std;

class Ceai: public Produs{
    private:
        bool zahar; //extra zahar sau nu
    public:
        Ceai(string nume, string tip, double pret): Produs(nume, "Ceai", pret)
        {
            this->zahar = zahar;
        }
        void setZahar(bool zahar)
        {
            this->zahar = zahar;
        }
        bool getZahar()
        {
            return zahar;
        }
};