
#include<iostream>
#include<string>
#include<fstream>
#include<cstring>

using namespace std;

class BibliotecaFiliala {
private:
    string denumire = "Filiala necunoscuta";
    char* adresa = nullptr;
    int nrAngajati = 0;
    bool areSalaLectura = false;

public:
    BibliotecaFiliala() {
    }

    BibliotecaFiliala(string denumire, const char* adresa,
        int nrAngajati, bool areSalaLectura) {

        this->denumire = denumire;
        this->nrAngajati = nrAngajati;
        this->areSalaLectura = areSalaLectura;

        if (adresa != nullptr) {
            this->adresa = new char[strlen(adresa) + 1];

            strcpy_s(this->adresa, strlen(adresa) + 1, adresa);
        }
    }

    ~BibliotecaFiliala() {
        if (this->adresa != nullptr) {
            delete[] this->adresa;
        }
    }

    BibliotecaFiliala(const BibliotecaFiliala& copie) {
        this->denumire = copie.denumire;
        this->nrAngajati = copie.nrAngajati;
        this->areSalaLectura = copie.areSalaLectura;

        if (copie.adresa != nullptr) {
            this->adresa = new char[strlen(copie.adresa) + 1];

            memcpy(this->adresa, copie.adresa,
                strlen(copie.adresa) + 1);
        }
        else {
            this->adresa = nullptr;
        }
    }

    friend void operator<<(ostream& out,
        const BibliotecaFiliala& b) {

        out << endl << "Denumire filiala: " << b.denumire;
        out << endl << "Numar angajati: " << b.nrAngajati;

        out << endl << (b.areSalaLectura ?
            "Are sala de lectura" :
            "Nu are sala de lectura");

        out << endl << (b.adresa != nullptr ?
            "Adresa: " + string(b.adresa) :
            "Adresa necunoscuta");
    }

    friend void operator<<(fstream& outFile,
        const BibliotecaFiliala& b) {

        outFile << b.denumire << endl;
        outFile << b.nrAngajati << endl;
        outFile << b.areSalaLectura << endl;

        if (b.adresa != nullptr) {
            outFile << b.adresa << endl;
        }
        else {
            outFile << "Necunoscuta" << endl;
        }
    }

    friend void operator>>(ifstream& inFile,
        BibliotecaFiliala& b) {

        inFile >> b.denumire;
        inFile >> b.nrAngajati;
        inFile >> b.areSalaLectura;

        if (b.adresa != nullptr) {
            delete[] b.adresa;
            b.adresa = nullptr;
        }

        char buffer[100];
        inFile >> buffer;

        if (inFile) {
            b.adresa = new char[strlen(buffer) + 1];

            strcpy_s(b.adresa, strlen(buffer) + 1, buffer);
        }
    }
};

int main() {

    BibliotecaFiliala filiala1(
        "FilialaNord",
        "StradaLibertatii",
        12,
        true
    );

    cout << "Informatii despre prima filiala:";
    cout << filiala1;

    
    fstream fileStream("Filiala.txt", ios::out);

    fileStream << filiala1;

    fileStream.close();

   
    BibliotecaFiliala filiala2;

    cout << endl << endl << "Inainte de citirea din fisier:";
    cout << filiala2;

   
    ifstream inputFileStream("Filiala.txt", ios::in);

    inputFileStream >> filiala2;

    inputFileStream.close();

    cout << endl << endl << "Dupa citirea din fisier:";
    cout << filiala2;

   
    BibliotecaFiliala filiala3 = filiala1;

    cout << endl << endl << "Obiect copiat:";
    cout << filiala3;

    return 0;
}
