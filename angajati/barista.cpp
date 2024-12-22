#include <iostream>
#include <string>
using namespace std;

class Barista: public Angajat//am folosit mostenire
{   
    private:
        float tips;
    public:
        Barista(string nume, string ora_inceput, string ora_sfarsit): Angajat(nume, "Barista", 2000, ora_inceput, ora_sfarsit)
        {
        }
        void setTips(float tips)
        {
            this->tips = tips;
        }
        float getTips()
        {
            return tips;
        }
};