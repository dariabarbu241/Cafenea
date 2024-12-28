#include <iostream>
#include <string>
using namespace std;

class Manager: public Angajat//am folosit mostenire
{
    public:
        Manager(string nume, string data, string ora_inceput, string ora_sfarsit): Angajat(nume, "Manager", 50, data, ora_inceput, ora_sfarsit)
        {
        }
};