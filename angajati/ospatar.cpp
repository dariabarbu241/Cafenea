#include <iostream>
#include <string>
using namespace std;

class Ospatar: public Angajat//am folosit mostenire
{
    public:
        Ospatar(string nume, string data, string ora_inceput, string ora_sfarsit): Angajat(nume, "Ospatar", 30, data, ora_inceput, ora_sfarsit)
        {
        }
};