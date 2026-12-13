
#include<iostream>
#include<string>

using namespace std;

class Carte {
private:
    float pret = 0;

public:
    Carte() {
    }

    Carte(float pret) {
        this->pret = pret;
    }

    float getPret() {
        return this->pret;
    }
};

class Biblioteca {
private:
  

    
    Carte* carti;
    int nrCarti;
    string denumire;

public:
    Biblioteca(int nrC, string den,
        float* preturi) {

        this->nrCarti = nrC;
        this->denumire = den;

        this->carti = new Carte[nrC];

        for (int i = 0; i < nrC; i++) {
            this->carti[i] = Carte(preturi[i]);
        }
    }

    Carte& operator[](int index) {
        if (index >= 0 && index < this->nrCarti) {
            return this->carti[index];
        }
        else {
            throw "Index-ul este in afara intervalului!";
        }
    }

    string getDenumire() {
        return this->denumire;
    }

    Biblioteca(const Biblioteca& b) {
        this->nrCarti = b.nrCarti;
        this->denumire = b.denumire;

        if (b.carti != nullptr) {
            this->carti = new Carte[b.nrCarti];

            for (int i = 0; i < b.nrCarti; i++) {
                this->carti[i] = b.carti[i];
            }
        }
        else {
            this->carti = nullptr;
        }
    }

    ~Biblioteca() {
        if (this->carti != nullptr) {
            delete[] this->carti;
        }
    }
};

int main() {

    float* preturi = new float[3] {50, 80, 120};

    Biblioteca b1(3, "Biblioteca Centrala", preturi);

    cout << endl << "Pretul primei carti din "
        << b1.getDenumire() << " este de "
        << b1[0].getPret() << " lei.";

    delete[] preturi;

    Biblioteca b2 = b1;

    cout << endl << "Pretul celei de-a doua carti din "
        << b2.getDenumire() << " este de "
        << b2[1].getPret() << " lei.";

    return 0;
}
