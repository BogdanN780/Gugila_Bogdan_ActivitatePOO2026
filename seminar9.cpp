
#include<iostream>
#include<string>
#include<fstream>
#include<cstring>

using namespace std;

class Biblioteca {
private:
    string denumire = "Necunoscuta";
    char* locatie = nullptr;
    int nrCarti = 0;
    bool estePublica = true;

public:
    Biblioteca() {
    }

    Biblioteca(string denumire, const char* locatie,
        int nrCarti, bool estePublica) {

        this->estePublica = estePublica;
        this->nrCarti = nrCarti;
        this->denumire = denumire;

        if (locatie != nullptr) {
            this->locatie = new char[strlen(locatie) + 1];
            strcpy_s(this->locatie, strlen(locatie) + 1, locatie);
        }
    }

    ~Biblioteca() {
        if (this->locatie != nullptr) {
            delete[] this->locatie;
        }
    }

    Biblioteca(const Biblioteca& copie) {
        this->estePublica = copie.estePublica;
        this->denumire = copie.denumire;
        this->nrCarti = copie.nrCarti;

        if (copie.locatie != nullptr) {
            this->locatie = new char[strlen(copie.locatie) + 1];

            memcpy(this->locatie, copie.locatie,
                strlen(copie.locatie) + 1);
        }
        else {
            this->locatie = nullptr;
        }
    }

    friend void operator<<(ostream& out, const Biblioteca& b) {
        out << endl << "Numar carti: " << b.nrCarti;
        out << endl << "Denumire: " << b.denumire;
        out << endl << (b.estePublica ? "Biblioteca publica" :
            "Biblioteca privata");

        out << endl << (b.locatie != nullptr ?
            "Locatie: " + string(b.locatie) :
            "Locatie default");
    }

    friend void operator<<(fstream& outFile, const Biblioteca& b) {
        outFile << b.nrCarti << endl;
        outFile << b.denumire << endl;
        outFile << b.estePublica << endl;

        if (b.locatie != nullptr) {
            outFile << b.locatie << endl;
        }
        else {
            outFile << "Necunoscuta" << endl;
        }
    }

    friend void operator>>(ifstream& inFile, Biblioteca& b) {
        inFile >> b.nrCarti;
        inFile >> b.denumire;
        inFile >> b.estePublica;

        if (b.locatie != nullptr) {
            delete[] b.locatie;
            b.locatie = nullptr;
        }

        char buffer[100];
        inFile >> buffer;

        if (inFile) {
            b.locatie = new char[strlen(buffer) + 1];

            strcpy_s(b.locatie, strlen(buffer) + 1, buffer);
        }
    }
};

int main() {

    Biblioteca bibliotecaCentrala(
        "BibliotecaCentrala", "PiataRomana", 1500, true);

    fstream fileStream("Biblioteca.txt", ios::out);

    fileStream << bibliotecaCentrala;

    fileStream.close();

    Biblioteca bibliotecaCopie;

    cout << bibliotecaCopie;

    ifstream inputFileStream("Biblioteca.txt", ios::in);

    inputFileStream >> bibliotecaCopie;

    inputFileStream.close();

    cout << endl << endl << "Biblioteca citita din fisier:";
    cout << bibliotecaCopie;

    return 0;
}
