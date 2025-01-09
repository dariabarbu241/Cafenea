#include <iostream>
#include <ctime>
#include <chrono>
#include <string>
#include <fstream>
#include <vector>
#include <algorithm>
#include <limits>
#include <chrono>
#include <iomanip>
#include "management/importCSV.cpp"

using namespace std;

void afisareEvenimente(Cafenea &cafenea);
void adaugaEveniment(Cafenea &cafenea);
void calculareProfitEv(Cafenea &cafenea);
void cumparaBilet(Cafenea &cafenea);

// functie pentru gestionarea evenimentelor
void gestionareEvenimente(Cafenea &cafenea)
{
    int optiuneEveniment;
    cout << "1. Afiseaza evenimentele" << endl;
    cout << "2. Adauga eveniment" << endl;
    cout << "3. Calculeaza profitul evenimentului" << endl;
    cout << "4. Cumpara bilet" << endl;
    cout << "5. Inapoi" << endl;

    cout << "Optiunea dvs: ";
    cin >> optiuneEveniment;

    switch (optiuneEveniment)
    {
    case 1:
        afisareEvenimente(cafenea); // afiseaza evenimente
        break;
    case 2:
        adaugaEveniment(cafenea); // adauga eveniment
        break;
    case 3:
        calculareProfitEv(cafenea); // calculeaza profitul
        break;
    case 4:
        cumparaBilet(cafenea); // cumpara bilet
    case 5:
        cout << "Inapoi la meniul principal." << endl;
        break;
    }
}

// afiseaza toate evenimentele inregistrate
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

// adauga un eveniment in sistem
void adaugaEveniment(Cafenea &cafenea)
{
    string numeEveniment, data, nrParticipantiStr, invitatiSpeciali, costuriStr, pretBiletStr;
    cout << "Introduceti numele evenimentului: ";
    cin.ignore(numeric_limits<streamsize>::max(), '\n'); // curata buffer-ul
    getline(cin, numeEveniment);
    cout << "Introduceti data evenimentului (YYYY-MM-DD): ";
    cin >> data;

    // verific daca data este in trecut
    time_t now = time(nullptr);
    tm *localTime = localtime(&now);

    stringstream today;
    today << (localTime->tm_year + 1900) << "-" 
          << setw(2) << setfill('0') << (localTime->tm_mon + 1) << "-" 
          << setw(2) << setfill('0') << localTime->tm_mday;

    if (data < today.str()) // daca data este in trecut
    {
        cout << "Evenimentul nu poate fi programat intr-o zi trecuta!" << endl;
        return;
    }

    // verific daca exista deja un eveniment in aceeasi zi
    for (auto pair : cafenea.getEvenimente())
    {
        if (pair.second.getDataEveniment() == data) // daca exista eveniment in aceeasi zi
        {
            cout << "Exista deja un eveniment in ziua selectata!" << endl;
            return;
        }
    }

    cout << "Introduceti numarul de locuri: ";
    cin >> nrParticipantiStr;
    cout << "Introduceti numele invitatilor speciali: ";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    getline(cin, invitatiSpeciali);
    cout << "Introduceti pretul biletului: ";
    cin >> pretBiletStr;
    cout << "Introduceti costurile evenimentului: ";
    cin >> costuriStr;

    try
    {
        int nrParticipanti = stoi(nrParticipantiStr); // converteste nrParticipantiStr in int
        double costuri = stod(costuriStr); // converteste costuriStr în double
        double pretBilet = stod(pretBiletStr); // converteste pretBiletStr în double

        // adaugare eveniment in memorie
        Eveniment eveniment(numeEveniment, data, nrParticipanti, invitatiSpeciali, pretBilet, costuri);
        cafenea.getEvenimente()[numeEveniment] = eveniment;

        // adaugare eveniment in fisier
        string filePath = cafenea.getOras() + "/" + cafenea.getOras() + "_evenimente.csv";
        ofstream file(filePath, ios::app);
        if (!file.is_open()) 
        {
            cout << "Nu am putut deschide fisierul pentru evenimente: " << filePath << endl;
            return;
        }

        file << numeEveniment << "," << data << "," << nrParticipanti << "," 
             << invitatiSpeciali << "," << pretBilet << "," << costuri << "\n";
        file.close();

        cout << "Evenimentul a fost adaugat cu succes in memorie si in fisierul CSV!" << endl;
    }
    catch (const invalid_argument &e)
    {
        cout << "Eroare la introducerea datelor: " << e.what() << endl;
    }
}

// calculeaza profitul unui eveniment
void calculareProfitEv(Cafenea &cafenea)
{
    string numeEveniment;
    cout << "Introduceti numele evenimentului pentru care doriti sa calculati profitul: ";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    getline(cin, numeEveniment);

    if (cafenea.getEvenimente().find(numeEveniment) != cafenea.getEvenimente().end()) // daca evenimentul exista
    {
        Eveniment eveniment = cafenea.getEvenimente()[numeEveniment];

        auto now = std::chrono::system_clock::now(); // obtine data curenta
        std::time_t now_time = std::chrono::system_clock::to_time_t(now);
        std::tm *now_tm = std::localtime(&now_time);

        std::ostringstream currentDateStream;
        currentDateStream << std::put_time(now_tm, "%Y-%m-%d"); // formateaza data curenta
        std::string currentDate = currentDateStream.str();

        // Compară datele
        if (eveniment.getDataEveniment() > currentDate) // daca evenimentul nu a avut loc inca
        {
            cout << "Evenimentul " << numeEveniment << " nu a avut loc inca!" << endl;
            return;
        }

        double profit = eveniment.getPretBilet() * eveniment.getnrParticipanti() - eveniment.getCosturi(); // calculeaza profitul
        cout << "Profitul evenimentului " << numeEveniment << " este: " << profit << " lei." << endl;
    }
    else
    {
        cout << "Evenimentul nu exista!" << endl; // daca evenimentul nu exista
    }
}

// cumpara un bilet pentru un eveniment
void cumparaBilet(Cafenea &cafenea)
{
    string numeEveniment;
    cout << "Introduceti numele evenimentului la care doriti sa cumparati bilet: ";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    getline(cin, numeEveniment);

    if (cafenea.getEvenimente().find(numeEveniment) != cafenea.getEvenimente().end()) // daca evenimentul exista
    {
        Eveniment &eveniment = cafenea.getEvenimente()[numeEveniment];
        int nrParticipanti = eveniment.getnrParticipanti();
        eveniment.setnrParticipanti(nrParticipanti + 1); // incrementeaza nr de participanti
        eveniment.setProfit(eveniment.getProfit() + eveniment.getPretBilet()); // actualizeaza profitul
        cout << "Bilet cumparat cu succes!" << endl;

        // actualizeaza fisierul CSV cu noile date
        string path = cafenea.getOras() + "/" + cafenea.getOras() + "_evenimente.csv";
        ofstream fout(path);
        if (fout.is_open())
        {
            for (const auto &pair : cafenea.getEvenimente()) // scrie toate evenimentele in fisier
            {
                Eveniment e = pair.second;
                fout << e.getNumeEveniment() << ","
                     << e.getDataEveniment() << ","
                     << e.getnrParticipanti() << ","
                     << e.getNumeInvitat() << ","
                     << e.getPretBilet() << ","
                     << e.getCosturi() << "\n";
            }
            fout.close(); // inchide fisierul
        }
        else
        {
            cout << "Eroare la deschiderea fișierului evenimente.csv!" << endl;
        }
    }
    else
    {
        cout << "Evenimentul nu exista!" << endl; // daca evenimentul nu exista
    }
}
