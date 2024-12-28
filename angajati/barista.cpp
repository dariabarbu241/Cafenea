#include <iostream>
#include <string>
using namespace std;

class Barista: public Angajat//am folosit mostenire
{   
    public:
        Barista(string nume, string data, string ora_inceput, string ora_sfarsit): Angajat(nume, "Barista", 20, data, ora_inceput, ora_sfarsit)
        {
        }
};