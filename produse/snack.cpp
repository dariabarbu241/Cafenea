#include <iostream>
#include <string>
using namespace std;

class Snack: public Produs{
    private:
        bool post; //daca este de post sau nu
    public:
        Snack(string nume, string tip, double pret): Produs(nume, "Ceai", pret)
        {
            this->post = post;
        }
        void setPost(bool post)
        {
            this->post = post;
        }
        bool getPost()
        {
            return post;
        }
};