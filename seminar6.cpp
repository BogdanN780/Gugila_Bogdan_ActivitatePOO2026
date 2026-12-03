
#include<iostream>
#include<string>
#include<stdexcept>

using namespace std;

enum TipBiblioteca { UNIVERSITARA = 1, PUBLICA = 2 };

class Biblioteca {
private:
    const int id;
    float taxaAbonament;
    string denumire;
    TipBiblioteca tip;
    int nrCarti;
    float* vectorPreturi;

public:
    static int nrBiblioteci;

   
    Biblioteca() :id(++nrBiblioteci) {
        this->denumire = "Biblioteca generala";
        this->nrCarti = 0;
        this->taxaAbonament = 0;
        this->tip = PUBLICA;
        this->vectorPreturi = nullptr;
    }

  
    Biblioteca(int id, float taxaAbonament, string denumire,
        TipBiblioteca tip, int nrCarti, float* vectorPreturi)
        :id(id) {

        this->denumire = denumire;
        this->taxaAbonament = taxaAbonament;
        this->tip = tip;
        this->nrCarti = nrCarti;

        if (nrCarti > 0 && vectorPreturi != nullptr) {
            this->vectorPreturi = new float[nrCarti];

            for (int i = 0; i < this->nrCarti; i++) {
                this->vectorPreturi[i] = vectorPreturi[i];
            }
        }
        else {
            this->nrCarti = 0;
            this->vectorPreturi = nullptr;
        }

        nrBiblioteci++;
    }

  
    Biblioteca(const Biblioteca& b) :id(++nrBiblioteci) {
        this->denumire = b.denumire;
        this->nrCarti = b.nrCarti;
        this->taxaAbonament = b.taxaAbonament;
        this->tip = b.tip;

        if (b.vectorPreturi != nullptr) {
            this->vectorPreturi = new float[b.nrCarti];

            for (int i = 0; i < b.nrCarti; i++) {
                this->vectorPreturi[i] = b.vectorPreturi[i];
            }
        }
        else {
            this->vectorPreturi = nullptr;
        }
    }

 
    Biblioteca& operator=(const Biblioteca& b) {
        if (this != &b) {
            this->denumire = b.denumire;
            this->taxaAbonament = b.taxaAbonament;
            this->nrCarti = b.nrCarti;
            this->tip = b.tip;

            if (this->vectorPreturi != nullptr) {
                delete[] this->vectorPreturi;
                this->vectorPreturi = nullptr;
            }

            if (b.vectorPreturi != nullptr) {
                this->vectorPreturi = new float[b.nrCarti];

                for (int i = 0; i < b.nrCarti; i++) {
                    this->vectorPreturi[i] = b.vectorPreturi[i];
                }
            }
        }

        return *this;
    }

   
    void afisareBiblioteca() {
        cout << endl << "Id: " << this->id;
        cout << endl << "Denumire: " << this->denumire;
        cout << endl << "Taxa abonament: " << this->taxaAbonament;
        cout << endl << "Nr carti: " << this->nrCarti;

        cout << endl << "Tip biblioteca: ";

        if (this->tip == UNIVERSITARA) {
            cout << "UNIVERSITARA";
        }
        else {
            cout << "PUBLICA";
        }

        if (this->nrCarti > 0) {
            cout << endl << "Preturi carti: ";

            for (int i = 0; i < this->nrCarti - 1; i++) {
                cout << this->vectorPreturi[i] << ", ";
            }

            cout << this->vectorPreturi[this->nrCarti - 1] << ".";
        }
    }

   
    int getNrCarti() {
        return this->nrCarti;
    }

    void setNrCarti(int nrCartiNou) {
        if (nrCartiNou >= 0) {
            this->nrCarti = nrCartiNou;
        }
        else {
            throw "Numar negativ de carti!";
        }
    }

   
    float* getVectorPreturi() {
        if (this->vectorPreturi == nullptr) {
            return nullptr;
        }

        float* vectorNou = new float[this->nrCarti];

        for (int i = 0; i < this->nrCarti; i++) {
            vectorNou[i] = this->vectorPreturi[i];
        }

        return vectorNou;
    }

 
    void setVectorPreturi(float* vector, int nr) {
        if (nr < 0 || (nr > 0 && vector == nullptr)) {
            throw "Vector invalid!";
        }

        float* vectorNou = nullptr;

        if (nr > 0) {
            vectorNou = new float[nr];

            for (int i = 0; i < nr; i++) {
                vectorNou[i] = vector[i];
            }
        }

        if (this->vectorPreturi != nullptr) {
            delete[] this->vectorPreturi;
        }

        this->vectorPreturi = vectorNou;
        this->nrCarti = nr;
    }

   
    ~Biblioteca() {
        if (this->vectorPreturi != nullptr) {
            delete[] this->vectorPreturi;
        }
    }

 
    bool operator<(const Biblioteca& b) {
        return this->nrCarti < b.nrCarti;
    }

   
    void operator+=(float taxaDeAdaugat) {
        this->taxaAbonament += taxaDeAdaugat;
    }

  
    bool operator!() {
        return this->taxaAbonament > 0;
    }

   
    float operator()(float valoareDeAdaugat) {
        return this->taxaAbonament + valoareDeAdaugat;
    }

   
    float& operator[](int index) {
        if (index >= 0 && index < this->nrCarti) {
            return this->vectorPreturi[index];
        }
        else {
            throw out_of_range("Index invalid!");
        }
    }

   
    friend ostream& operator<<(ostream& out, const Biblioteca& b) {
        out << endl << "Operator de afisare: ";
        out << endl << "Id: " << b.id;
        out << endl << "Denumire: " << b.denumire;
        out << endl << "Taxa abonament: " << b.taxaAbonament;
        out << endl << "Tip biblioteca: ";

        if (b.tip == UNIVERSITARA) {
            out << "UNIVERSITARA";
        }
        else {
            out << "PUBLICA";
        }

        out << endl << "Nr carti: " << b.nrCarti;

        if (b.vectorPreturi != nullptr) {
            out << endl << "Preturi carti: ";

            for (int i = 0; i < b.nrCarti; i++) {
                out << b.vectorPreturi[i] << " lei, ";
            }
        }

        return out;
    }

  
    friend istream& operator>>(istream& in, Biblioteca& b);

   
    Biblioteca operator++(int) {
        Biblioteca copie = *this;
        this->taxaAbonament++;

        return copie;
    }

  
    Biblioteca operator++() {
        this->taxaAbonament++;

        return *this;
    }

  
    explicit operator int() {
        return this->nrCarti;
    }
};


int Biblioteca::nrBiblioteci = 0;


istream& operator>>(istream& in, Biblioteca& b) {
    cout << endl << "Taxa abonament: ";
    in >> b.taxaAbonament;

    cout << endl << "Denumire: ";
    in >> b.denumire;

    cout << endl << "Tip biblioteca (1-UNIVERSITARA, 2-PUBLICA): ";
    int tip;
    in >> tip;

    if (tip == 1) {
        b.tip = UNIVERSITARA;
    }
    else if (tip == 2) {
        b.tip = PUBLICA;
    }
    else {
        in.setstate(ios::failbit);
        return in;
    }

    cout << endl << "Nr carti: ";
    int nr;
    in >> nr;

    if (!in || nr < 0) {
        in.setstate(ios::failbit);
        return in;
    }

    float* vectorNou = nullptr;

    if (nr > 0) {
        vectorNou = new float[nr];

        cout << endl << "Preturi carti: ";

        for (int i = 0; i < nr; i++) {
            cout << endl << "vectorPreturi[" << i << "]: ";
            in >> vectorNou[i];

            if (!in) {
                delete[] vectorNou;
                return in;
            }
        }
    }

    if (b.vectorPreturi != nullptr) {
        delete[] b.vectorPreturi;
    }

    b.nrCarti = nr;
    b.vectorPreturi = vectorNou;

    return in;
}


int main() {

    Biblioteca bibliotecaGenerala;

 
    bibliotecaGenerala += 400;

   
    if (!bibliotecaGenerala) {
        cout << endl << "Taxa abonament nenula!";
    }
    else {
        cout << endl << "Taxa abonament nula!";
    }

   
    cout << endl << "Apel operator functie: "
        << bibliotecaGenerala(10);

  
    cout << bibliotecaGenerala;

  
    Biblioteca b1 = bibliotecaGenerala++;

    cout << endl << "Dupa postincrementare:";
    cout << b1;
    cout << bibliotecaGenerala;

  
    Biblioteca b2 = ++bibliotecaGenerala;

    cout << endl << "Dupa preincrementare:";
    cout << b2;
    cout << bibliotecaGenerala;

  
    float* vectorPreturi = new float[3] {35, 27, 41};

    Biblioteca* bibliotecaCentrala =
        new Biblioteca(7, 800, "Centrala",
            UNIVERSITARA, 3, vectorPreturi);

    delete[] vectorPreturi;

    bibliotecaCentrala->afisareBiblioteca();

  
    Biblioteca bibliotecaPublica = *bibliotecaCentrala;
    bibliotecaPublica.afisareBiblioteca();

  
    if (bibliotecaGenerala < *bibliotecaCentrala) {
        cout << endl << "Biblioteca Generala are mai putine carti!";
    }
    else if (*bibliotecaCentrala < bibliotecaGenerala) {
        cout << endl << "Biblioteca Centrala are mai putine carti!";
    }
    else {
        cout << endl << "Bibliotecile au acelasi numar de carti!";
    }

   
    (*bibliotecaCentrala)[0] = 24;

    cout << endl << "Apel operator index: "
        << (*bibliotecaCentrala)[0];

  
    cout << endl << "Numar carti: "
        << (int)(*bibliotecaCentrala);

  
    cout << bibliotecaPublica;

    cout << endl << "Am construit "
        << Biblioteca::nrBiblioteci << " biblioteci!";

    delete bibliotecaCentrala;

    return 0;
}
