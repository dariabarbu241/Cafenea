#include <iostream>
#include <string>
using namespace std;

class Ospatar: public Angajat//am folosit mostenire
{
    private:
        float tips;
    public:
        Ospatar(string nume, string ora_inceput, string ora_sfarsit): Angajat(nume, "Barista", 3000, ora_inceput, ora_sfarsit)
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