#include <iostream>
#include <string>
using namespace std;

class Manager: public Angajat//am folosit mostenire
{
    public:
        Manager(string nume, string ora_inceput, string ora_sfarsit): Angajat(nume, "Manager", 5000, ora_inceput, ora_sfarsit)
        {
        }
};