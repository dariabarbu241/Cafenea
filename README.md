## Tema Cafenele - Barbu Daria-Stefania

### Constructori si Destructori
- Am folosit constructori default si cu parametrii specificati pentru a instantia obiecte in functie de anumite atribute.

### Incapsulare
- Fiecare clasa are parametrii de tip private, care sunt accesati din alte clase si metode prin setteri si getteri.

### Mostenire si Polimorfism
- Fiecare functie (ospatar, manager, barista) mosteneste clasa Angajat, adaugand salariu diferit pentru fiecare dintre acestea.
- Fiecare tip de produs (cafea, ceai, snack, desert) mosteneste clasa de baza Produs, adaugand atribute noi pentru fiecare (temp, post, zahar).
- In clasa de baza Cafenea, datele sunt structurate in vector de obiecte Angajat si vector de obiecte Produs

### Abstractizare
- Separarea logicii in pachete si clase distincte precum Angajat, Produs, Comanda, Cafenea, Eveniment.

### Exceptii
- Am folosit try catch, de exemplu, in fisierul importCSV, pentru a returna eroare in cazul in care nu se pot importa produse sau comenzi.

### Design Patters
- Am folosit Factory Pattern atât pentru crearea angajaților (Barista, Ospatar, Manager), cât și pentru produsele din cafenea (Cafea, Ceai, Desert)
- În loc să creez manual fiecare tip de angajat/produs, am implementat o metodă statică creeazaAngajat/creeazaProdus în clasa factoryAngajati/produsFactory, care primește informațiile necesare și returnează un obiect de tipul corespunzător.

### Structura fisierelor csv
- Am creat fisiere pentru fiecare oras, 4 in romana si 4 in engleza
- Pentru rapoarte am creat un fisier txt in care se afiseaza informatiile.

### Demo Video


### Matricea de testare
![alt text](image-2.png)

### Diagrama arhitecturala
![alt text](image-3.png)

