#include<iostream>
#include<string>
#include<fstream>
#include "management/importCSV.cpp"
using namespace std;


int main()
{
    Cafenea cafenea("Bucuresti");
    importAngajati(cafenea);
    importProduse(cafenea);
    importComenzi(cafenea);
    cafenea.afisareProfitPeZi();
    return 0;
}