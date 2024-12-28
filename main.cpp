#include <iostream>
#include <string>
#include <fstream>
#include <vector>
#include <algorithm>
#include <limits>
#include <chrono>
#include <iomanip>
#include "management/importCSV.cpp"
using namespace std;

void gestionareAngajati(Cafenea &cafenea);
void gestionareProduse(Cafenea &cafenea);
void gestionareComenzi(Cafenea &cafenea);
void gestionareEvenimente(Cafenea &cafenea);
void generareRaport(Cafenea &cafenea);

void afiseazaMeniuPrincipal(vector<Cafenea> &cafenele)
{
    cout << "Bine ati venit la cafeneaua DariaPan!" << endl;
    cout << "Selectati orasul: " << endl;
    for (int i = 0; i < cafenele.size(); ++i)
    {
        cout << i << ". " << cafenele[i].getOras() << endl;
    }
    cout << "Optiunea dvs: ";
}

int main()
{
    vector<Cafenea> cafenele(5);
    cafenele[0] = Cafenea("Bucuresti");
    cafenele[1] = Cafenea("Cluj-Napoca");
    cafenele[2] = Cafenea("Iasi");
    cafenele[3] = Cafenea("Timisoara");
    cafenele[4] = Cafenea("Brasov");

    importAngajati(cafenele[0]);
    importProduse(cafenele[0]);
    importComenzi(cafenele[0]);
    importEvenimente(cafenele[0]);

    bool ruleaza = true; // Flag pentru controlul meniului principal

    afiseazaMeniuPrincipal(cafenele);

    int optiuneOras;
    cin >> optiuneOras;

    if (optiuneOras < 0 || optiuneOras >= cafenele.size())
    {
        cout << "Optiune invalida pentru oras!" << endl;
        return 0;
    }

        Cafenea &cafeneaSelectata = cafenele[optiuneOras];
    while (ruleaza)
    {
        int optiuneInfo;
        cout << "Ati selectat cafeneaua din " << cafeneaSelectata.getOras() << ". Ce informatii v-ar interesa?" << endl;
        cout << "1. Gestionarea angajatilor" << endl;
        cout << "2. Stocuri si produse" << endl;
        cout << "3. Comenzi si costuri" << endl;
        cout << "4. Evenimente speciale" << endl;
        cout << "5. Raportari" << endl;
        cout << "6. Iesire" << endl;
        cout << "Optiunea dvs: ";
        cin >> optiuneInfo;

        switch (optiuneInfo)
        {
        case 1:
            gestionareAngajati(cafeneaSelectata);
            break;
        case 2:
            gestionareProduse(cafeneaSelectata);
            break;
        case 3:
            gestionareComenzi(cafeneaSelectata);
            break;
        case 4:
            gestionareEvenimente(cafeneaSelectata);
            break;
        case 5:
            generareRaport(cafeneaSelectata);
            break;
        case 6:
            cout << "La revedere!" << endl;
            ruleaza = false; // Se oprește bucla
            break;
        default:
            cout << "Optiune invalida in meniul principal!" << endl;
            break;
        }
    }
    return 0;
}

void adaugaAngajat(Cafenea &cafenea, const string &nume);
void stergeAngajat(Cafenea &cafenea, const string &nume);
void afiseazaSalariuAngajat(Cafenea &cafenea, const string &nume);
void afiseazaFunctieAngajat(Cafenea &cafenea, const string &nume);
void afiseazaProgramAngajat(Cafenea &cafenea, const string &nume);

bool angajatExista(vector<Angajat> &angajati, string &nume)
{
    return std::find_if(angajati.begin(), angajati.end(),
                        [&nume](Angajat &angajat)
                        {
                            return angajat.getNume() == nume;
                        }) != angajati.end();
}

void gestionareAngajati(Cafenea &cafenea)
{
    int optiuneAngajat;
    string nume;
    cout << "Introduceti numele angajatului: ";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    getline(cin, nume);

    cout << "1. Adaugare angajat" << endl;
    cout << "2. Stergere angajat" << endl;
    cout << "3. Salariu/ora angajat" << endl;
    cout << "4. Functie angajat" << endl;
    cout << "5. Program angajat" << endl;
    cout << "6. Inapoi" << endl;

    cout << "Optiunea dvs: ";
    cin >> optiuneAngajat;

    switch (optiuneAngajat)
    {
    case 1:
        adaugaAngajat(cafenea, nume);
        break;
    case 2:
        stergeAngajat(cafenea, nume);
        break;
    case 3:
        afiseazaSalariuAngajat(cafenea, nume);
        break;
    case 4:
        afiseazaFunctieAngajat(cafenea, nume);
        break;
    case 5:
        afiseazaProgramAngajat(cafenea, nume);
        break;
    case 6:
        cout << "Inapoi la meniul principal." << endl;
        break;
    default:
        cout << "Optiune invalida!" << endl;
        break;
    }
}

void adaugaAngajat(Cafenea &cafenea, const string &nume)
{
    if (angajatExista(cafenea.getAngajati(), const_cast<string &>(nume)))
    {
        cout << "Angajatul exista deja!" << endl;
    }
    else
    {
        string functie, data, ora_inceput, ora_sfarsit;
        cout << "Introduceti functia angajatului: ";
        cin >> functie;
        cout << "Introduceti ora de inceput a programului: ";
        cin >> data;
        cout << "Introduceti data turei: ";
        cin >> ora_inceput;
        cout << "Introduceti ora de sfarsit a programului: ";
        cin >> ora_sfarsit;

        Angajat angajat = *AngajatFactory::creeazaAngajat(nume, functie, data, ora_inceput, ora_sfarsit);
        cafenea.adaugaAngajat(angajat);
        cout << "Angajat adaugat cu succes!" << endl;
    }
}

void stergeAngajat(Cafenea &cafenea, const string &nume)
{
    if (!angajatExista(cafenea.getAngajati(), const_cast<string &>(nume)))
    {
        cout << "Angajatul nu exista!" << endl;
    }
    else
    {
        cafenea.stergeAngajat(nume);
        cout << "Angajat sters cu succes!" << endl;
    }
}

void afiseazaSalariuAngajat(Cafenea &cafenea, const string &nume)
{
    if (!angajatExista(cafenea.getAngajati(), const_cast<string &>(nume)))
    {
        cout << "Angajatul nu exista!" << endl;
    }
    else
    {
        Angajat angajat = cafenea.findAngajat(nume); // presupunem că getAngajat returnează referință
        cout << "Salariul pe ora al angajatului " << nume << " este: " << angajat.getSalariu() << " lei." << endl;
    }
    return;
}

void afiseazaFunctieAngajat(Cafenea &cafenea, const string &nume)
{
    if (!angajatExista(cafenea.getAngajati(), const_cast<string &>(nume)))
    {
        cout << "Angajatul nu exista!" << endl;
    }
    else
    {
        Angajat angajat = cafenea.findAngajat(nume);
        cout << "Functia angajatului " << nume << " este: " << angajat.getFunctie() << "." << endl;
    }
    return;
}

void afiseazaProgramAngajat(Cafenea &cafenea, const string &nume)
{
    if (!angajatExista(cafenea.getAngajati(), const_cast<string &>(nume)))
    {
        cout << "Angajatul nu exista!" << endl;
    }
    else
    {
        Angajat angajat = cafenea.findAngajat(nume);
        cout << "Programul angajatului " << nume << " este de la "
             << angajat.getOraInceput() << " la " << angajat.getOraSfarsit() << "." << endl;
    }
    return;
}

void adaugaProdus(Cafenea &cafenea, const string &nume);
void stergeProdus(Cafenea &cafenea, const string &nume);
void verificCantitateProdus(Cafenea &cafenea, const string &nume);

void gestionareProduse(Cafenea &cafenea)
{
    int optiuneProdus;
    string nume;
    cout << "Introduceti numele produsului: ";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    getline(cin, nume);

    cout << "1. Adaugare produs" << endl;
    cout << "2. Stergere produs" << endl;
    cout << "3. Verificare cantitate produs" << endl;
    cout << "4. Inapoi" << endl;

    cout << "Optiunea dvs: ";
    cin >> optiuneProdus;

    switch (optiuneProdus)
    {
    case 1:
        adaugaProdus(cafenea, nume);
        break;
    case 2:
        stergeProdus(cafenea, nume);
        break;
    case 3:
        verificCantitateProdus(cafenea, nume);
        break;
    case 4:
        cout << "Inapoi la meniul principal." << endl;
        break;
    default:
        cout << "Optiune invalida!" << endl;
        break;
    }
}
void adaugaProdus(Cafenea &cafenea, const string &nume)
{
    if (cafenea.getStoc().find(nume) != cafenea.getStoc().end())
    {
        cout << "Produsul exista deja!" << endl;
    }
    else
    {
        string categorie;
        cout << "Introduceti categoria produsului: ";
        cin >> categorie;
        double pret;
        cout << "Introduceti pretul produsului: ";
        cin >> pret;
        int cantitate;
        cout << "Introduceti cantitatea produsului: ";
        cin >> cantitate;

        cafenea.getPreturi()[nume] = pret;
        cafenea.getStoc()[nume] = cantitate;

        try
        {
            Produs produs = *ProdusFactory::creeazaProdus(categorie, nume, pret, cantitate);
            cafenea.adaugaProdus(produs);
            cout << "Produs adaugat cu succes!" << endl;
        }
        catch (const invalid_argument &e)
        {
            cout << "Eroare la crearea produsului: " << e.what() << endl;
        }
    }
}

void stergeProdus(Cafenea &cafenea, const string &nume)
{
    if (cafenea.getStoc().find(nume) == cafenea.getStoc().end())
    {
        cout << "Produsul nu exista!" << endl;
    }
    else
    {
        cafenea.stergeProdus(nume);
        cout << "Produs sters cu succes!" << endl;
    }
}

void verificCantitateProdus(Cafenea &cafenea, const string &nume)
{
    if (cafenea.getStoc().find(nume) == cafenea.getStoc().end())
    {
        cout << "Produsul nu exista!" << endl;
    }
    else
    {
        cout << "Cantitatea produsului " << nume << " este: " << cafenea.getStoc()[nume] << "." << endl;
    }
    return;
}

void adaugaComanda(Cafenea &cafenea);
void calculareProfit(Cafenea &cafenea);
void afisareClientiFideli(Cafenea &cafenea);

void gestionareComenzi(Cafenea &cafenea)
{
    int optiuneComanda;

    cout << "1. Adaugare comanda" << endl;
    cout << "2. Calculare profit dintr-o anumita zi" << endl;
    cout << "3. Afisare clienti fideli" << endl;
    cout << "4. Inapoi" << endl;

    cout << "Optiunea dvs: ";
    cin >> optiuneComanda;

    switch (optiuneComanda)
    {
    case 1:
        adaugaComanda(cafenea);
        break;
    case 2:
        calculareProfit(cafenea);
        break;
    case 3:
        afisareClientiFideli(cafenea);
        break;
    case 4:
        cout << "Inapoi la meniul principal." << endl;
        break;
    }
}

void adaugaComanda(Cafenea &cafenea)
{
    string numeClient;
    cout << "Introduceti numele clientului: ";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    getline(cin, numeClient);

    map<string, int> &nrComenzi = cafenea.getNrComenzi(); //referinta la map ul nrComenzi

    if (nrComenzi.find(numeClient) != nrComenzi.end())
    {
        nrComenzi[numeClient]++; // crestem nr de comenzi
    }
    else
    {
        nrComenzi[numeClient] = 1; // e prima comanda a unui client nou
    }

    vector<string> produseComandate;
    vector<Produs> produse = cafenea.getProduse(); // stocul de produse din cafenea
    string produs;
    char raspuns;
    bool comandaValida = true;

    do
    {
        cout << "Introduceti numele produsului dorit: ";
        getline(cin, produs);

        auto gasit = find_if(produse.begin(), produse.end(),
                          [&produs](Produs &p)
                          { return p.getNume() == produs; });

        if (gasit == produse.end() || gasit->getCantitate() <= 0)
        {
            cout << "Produsul " << produs << " nu exista sau nu este pe stoc!" << endl;
            comandaValida = false;
        }
        else
        {
            produseComandate.push_back(produs);
        }

        cout << "Doriti sa adaugati alt produs? (d/n): ";
        cin >> raspuns;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');//goleste bufferul
    } while (raspuns == 'd' || raspuns == 'D');

    if (!comandaValida || produseComandate.empty())
    {
        cout << "Comanda nereusita din cauza produselor lipsa." << endl;
        return;
    }

    vector<Produs> produseComandateObj; // vector de produse comandate

    auto now = chrono::system_clock::now();
    auto time = chrono::system_clock::to_time_t(now);

    // convertim data in string
    stringstream ss;
    ss << put_time(localtime(&time), "%Y-%m-%d");
    string dataComanda = ss.str();

    ostringstream comandaString;//adaug comanda in fisierul csv
    comandaString << numeClient << "," << dataComanda << ",";

    for (size_t i = 0; i < produseComandate.size(); ++i)
    {
        const auto &produs = produseComandate[i];
        auto gasit = find_if(produse.begin(), produse.end(),
                          [&produs](Produs &p)
                          { return p.getNume() == produs; });

        if (gasit != produse.end())
        {
            gasit->setCantitate(gasit->getCantitate() - 1); // scad 1 din stoc
            produseComandateObj.push_back(*gasit);
            cafenea.getStoc()[produs] = gasit->getCantitate(); // actualizez stocul

            comandaString << produs; // adauga produsul in comanda

            if (i != produseComandate.size() - 1)
            {                         // daca nu e ultimul produs
                comandaString << ","; // pun virgula doar intre produse
            }
        }
    }

    // cream comanda
    Comanda comanda = Comanda(numeClient, dataComanda, produseComandateObj);

    ofstream file("comenzi.csv", ios::app); // adaug in fisier
    if (file.is_open())
    {
        file << "\n"
             << comandaString.str();
        file.close();
        cout << "Comanda a fost plasata cu succes" << endl;
        if(cafenea.getNrComenzi()[numeClient] > 5)
        {
            cout << numeClient << " este client fidel" << endl;
            comanda.setPretTotal(comanda.getPretTotal() / 2); //reducere de 50% pentru clientii fideli
        }
        cout << "Pret total: " << comanda.getPretTotal() << " lei" << endl;
        cafenea.getProfitPeZi()[dataComanda] += comanda.getPretTotal(); // adaug la profitul pe zi
    }
    else
    {
        cout << "Eroare la salvarea comenzii in fisier!" << endl;
    }
}

void calculareProfit(Cafenea &cafenea)
{
    string data;
    cout << "Introduceti data pentru care doriti sa calculati profitul (YYYY-MM-DD): ";
    cin >> data;

    if (cafenea.getProfitPeZi().find(data) != cafenea.getProfitPeZi().end())
    {
        cout << "Profitul din data de " << data << " este: " << cafenea.getProfitPeZi()[data] << " lei." << endl;
    }
    else
    {
        cout << "Nu exista date pentru aceasta zi." << endl;
    }
}

void afisareClientiFideli(Cafenea &cafenea)
{
    for (auto const &x : cafenea.getNrComenzi())
    {
        if (x.second > 5)
        {
            cout << x.first << " este client fidel" << endl;
        }
    }
}

void afisareEvenimente(Cafenea &cafenea);
void adaugaEveniment(Cafenea &cafenea);
void calculareProfitEv(Cafenea &cafenea);
void cumparaBilet(Cafenea &cafenea);

void gestionareEvenimente(Cafenea &cafenea)
{
    int optiuneEveniment;
    cout << "1. Afiseaza evenimentele din luna curenta" << endl;
    cout << "2. Adauga eveniment" << endl;
    cout << "3. Calculeaza profitul evenimentului" << endl;
    cout << "4. Cumpara bilet" << endl;
    cout << "5. Inapoi" << endl;

    cout << "Optiunea dvs: ";
    cin >> optiuneEveniment;

    switch (optiuneEveniment)
    {
    case 1:
        afisareEvenimente(cafenea);
        break;
    case 2:
        adaugaEveniment(cafenea);
        break;
    case 3:
        calculareProfitEv(cafenea);
        break;
    case 4: 
        cumparaBilet(cafenea);
    case 5:
        cout << "Inapoi la meniul principal." << endl;
        break;
    }
}

void afisareEvenimente(Cafenea &cafenea)
    {
        for (auto &x : cafenea.getEvenimente())
        {
            cout << "Nume eveniment: " << x.second.getNumeEveniment() << endl;
            cout << "Data eveniment: " << x.second.getDataEveniment() << endl;
            cout << "Nume invitat: " << x.second.getNumeInvitat() << endl;
            cout << "Pret bilet: " << x.second.getPretBilet() << endl;
            cout << "Numar participanti: " << x.second.getnrParticipanti() << endl;
            cout << "Costuri: " << x.second.getCosturi() << endl;
            cout << endl;
        }
    }

    void adaugaEveniment(Cafenea &cafenea)
    {
        string numeEveniment, data, nrParticipantiStr, invitatiSpeciali, costuriStr, pretBiletStr;
        cout << "Introduceti numele evenimentului: ";
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        getline(cin, numeEveniment);
        cout << "Introduceti data evenimentului: ";
        cin >> data;
        cout << "Introduceti numarul de locuri: ";
        cin >> nrParticipantiStr;
        cout << "Introduceti numele invitatilor speciali: ";
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        getline(cin, invitatiSpeciali);
        cout << "Introduceti costurile evenimentului: ";
        cin >> costuriStr;
        cout << "Introduceti pretul biletului: ";
        cin >> pretBiletStr;

        int nrParticipanti = stoi(nrParticipantiStr);
        double costuri = stod(costuriStr);
        double pretBilet = stod(pretBiletStr);

        Eveniment eveniment(numeEveniment, data, nrParticipanti, invitatiSpeciali, costuri, pretBilet);
        cafenea.getEvenimente()[numeEveniment] = eveniment;
    }

    void calculareProfitEv(Cafenea &cafenea)
    {
        string numeEveniment;
        cout << "Introduceti numele evenimentului pentru care doriti sa calculati profitul: ";
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        getline(cin, numeEveniment);

        if (cafenea.getEvenimente().find(numeEveniment) != cafenea.getEvenimente().end())
        {
            Eveniment eveniment = cafenea.getEvenimente()[numeEveniment];
            double profit = eveniment.getPretBilet() * eveniment.getnrParticipanti() - eveniment.getCosturi();
            cout << "Profitul evenimentului " << numeEveniment << " este: " << profit << " lei." << endl;
        }
        else
        {
            cout << "Evenimentul nu exista!" << endl;
        }
    }

    void cumparaBilet(Cafenea &cafenea)
    {
        string numeEveniment;
        cout << "Introduceti numele evenimentului la care doriti sa cumparati bilet: ";
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        getline(cin, numeEveniment);

        if (cafenea.getEvenimente().find(numeEveniment) != cafenea.getEvenimente().end())
        {
            Eveniment &eveniment = cafenea.getEvenimente()[numeEveniment];
            int nrParticipanti = eveniment.getnrParticipanti();
            eveniment.setnrParticipanti(nrParticipanti + 1);
            eveniment.setProfit(eveniment.getProfit() + eveniment.getPretBilet());
            cout << "Bilet cumparat cu succes!" << endl;

            ofstream fout("evenimente.csv");
            if (fout.is_open())
            {
            for (const auto &pair : cafenea.getEvenimente())
            {
                Eveniment e = pair.second;
                fout << e.getNumeEveniment() << ","
                    << e.getDataEveniment() << ","
                    << e.getnrParticipanti() << ","
                    << e.getNumeInvitat() << ","
                    << e.getPretBilet() << ","
                    << e.getCosturi() << "\n";
            }
            fout.close();
        }
        else
        {
            cout << "Eroare la deschiderea fișierului evenimente.csv!" << endl;
        }
        }
        else
        {
            cout << "Evenimentul nu exista!" << endl;
        }
    }
double calculeazaSalariiZilnice(Cafenea &cafenea, string data)
{
    double totalSalarii = 0;
    for (auto angajat : cafenea.getAngajati())
    {   
        if (angajat.getData() == data)
            totalSalarii += angajat.getSalariu() * (stod(angajat.getOraSfarsit()) - stod(angajat.getOraInceput()));
    }
    return totalSalarii;
}

void generareRaport(Cafenea &cafenea)
{
    cout << "Introduceti data pentru care doriti sa generati raportul (YYYY-MM-DD): ";
    string data;
    cin >> data;
    cout<< "Raportul pentru data de " << data << " este: " << endl;
    double venituri = 0;
    Eveniment *eveniment = nullptr;
    for (auto ev : cafenea.getEvenimente())
    {
        if (ev.second.getDataEveniment() == data)
        {
            eveniment = &ev.second;
        }
    }
    if (eveniment == nullptr)
    {
        cout << "Nu au avut loc evenimente in aceasta zi.\n";
    } else {
        venituri = eveniment->getnrParticipanti() * eveniment->getPretBilet() - eveniment->getCosturi();
        cout << "Venituri din eveniment (" << eveniment->getNumeEveniment() << "): " 
        << fixed << setprecision(2) << venituri << " RON\n";
    }

    double venituriTotale = venituri + cafenea.getProfitPeZi()[data];
    cout << "Total venituri: " << fixed << setprecision(2) << venituri + cafenea.getProfitPeZi()[data] << " RON\n\n";

    double salariiAngajati = calculeazaSalariiZilnice(cafenea, data);
    cout << "Salarii angajați: " << fixed << setprecision(2) << salariiAngajati << " RON\n";

    double profit = venituriTotale - salariiAngajati;
    cout << "Profit: " << fixed << setprecision(2) << profit << " RON\n\n";
}
