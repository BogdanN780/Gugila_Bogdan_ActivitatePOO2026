
#include<iostream>
#include<string>

using namespace std;

class ExceptieCustom : public exception {
public:
    ExceptieCustom(const char* mesaj) : exception(mesaj) {
    }
};

class Biblioteca {
protected:
    const int id;
    string denumire;
    float taxaAbonament;

public:
    static const float TAXA_MINIMA;

    Biblioteca() : id(0), denumire("Biblioteca Centrala"), taxaAbonament(50) {
    }

    Biblioteca(int idB, string denumireB, float taxaB)
        : id(idB), denumire(denumireB), taxaAbonament(taxaB) {

        if (taxaAbonament < TAXA_MINIMA) {
            throw ExceptieCustom("Taxa de abonament prea mica!");
        }
    }

    virtual void afisare() {
        cout << endl << "Id: " << this->id;
        cout << endl << "Denumire: " << this->denumire;
        cout << endl << "Taxa abonament: " << this->taxaAbonament;
    }

    virtual ~Biblioteca() {
    }

    virtual float getProcentReducere() = 0;
};

const float Biblioteca::TAXA_MINIMA = 1;

class BibliotecaRedusa : public Biblioteca {
private:
    float procentReducere;

public:
    BibliotecaRedusa() : Biblioteca() {
        this->procentReducere = 0;
    }

    BibliotecaRedusa(int idB, string denumireB, float taxaB,
        float procentReducereB)
        : Biblioteca(idB, denumireB, taxaB) {

        this->procentReducere = procentReducereB;
    }

    void afisare() {
        this->Biblioteca::afisare();
        cout << endl << "Procent reducere: "
            << this->procentReducere;
    }

    float getProcentReducere() {
        return this->procentReducere;
    }
};

class Operatie {
public:
    virtual int adunare(int a, int b) = 0;
    virtual int scadere(int a, int b) = 0;
};

class Calculator : public Operatie {
public:
    Calculator() {
    }

    int adunare(int a, int b) {
        return a + b;
    }

    int scadere(int a, int b) {
        return a - b;
    }
};

int main() {

    Biblioteca* vectorBiblioteci[3];

    vectorBiblioteci[0] = new BibliotecaRedusa(
        1, "Biblioteca Centrala", 50, 10);

    vectorBiblioteci[1] = new BibliotecaRedusa(
        2, "Biblioteca Judeteana", 40, 15);

    vectorBiblioteci[2] = new BibliotecaRedusa(
        3, "Biblioteca Universitara", 60, 20);

    for (int i = 0; i < 3; i++) {
        vectorBiblioteci[i]->afisare();

        cout << endl << "Reducere: "
            << vectorBiblioteci[i]->getProcentReducere() << "%";

        delete vectorBiblioteci[i];
    }

    Biblioteca* pBiblioteca = new BibliotecaRedusa();

    pBiblioteca->afisare();

    delete pBiblioteca;

    Operatie* calcul = new Calculator();

    cout << endl << endl << "Adunare: "
        << calcul->adunare(4, 7);

    cout << endl << "Scadere: "
        << calcul->scadere(10, 3);

    delete calcul;

    return 0;
}
