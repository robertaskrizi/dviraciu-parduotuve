#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>

using namespace std;

const int MAX_PREKIU = 100;

// funkciju prototipai
bool nuskaitytiDuomenis(string kategorijos[], string pavadinimai[], double kainos[], int kiekiai[], int &n);
double eilutesSuma(double kaina, int kiekis);
double nuolaida(double suma, int kiekis);
double visaSuma(double kainos[], int kiekiai[], int n);
double visaNuolaida(double kainos[], int kiekiai[], int n);
double kategorijosSuma(string kategorijos[], double kainos[], int kiekiai[], int n, string kategorija);
int spausdintiLentele(ostream &out, string kategorijos[], string pavadinimai[], double kainos[], int kiekiai[], int n, string kategorija);
void spausdintiSumas(ostream &out, double kainos[], int kiekiai[], int n);
void spausdintiKategorijuSumas(ostream &out, string kategorijos[], double kainos[], int kiekiai[], int n);
void spausdintiAtaskaita(ostream &out, string kategorijos[], string pavadinimai[], double kainos[], int kiekiai[], int n);
bool issaugotiAtaskaita(string kategorijos[], string pavadinimai[], double kainos[], int kiekiai[], int n);
void rodytiKategorija(string kategorijos[], string pavadinimai[], double kainos[], int kiekiai[], int n);

int main()
{
    string kategorijos[MAX_PREKIU];
    string pavadinimai[MAX_PREKIU];
    double kainos[MAX_PREKIU];
    int kiekiai[MAX_PREKIU];
    int n;

    if (nuskaitytiDuomenis(kategorijos, pavadinimai, kainos, kiekiai, n) == false)
    {
        cout << "Programa baigiama." << endl;
        return 1;
    }

    string pasirinkimas;

    do
    {
        cout << endl << "===== MENIU =====" << endl;
        cout << "1. Perziureti visas uzsakymo prekes" << endl;
        cout << "2. Perziureti pasirinktos kategorijos prekes" << endl;
        cout << "3. Perziureti viso uzsakymo sumas" << endl;
        cout << "4. Perziureti sumas pagal kategorijas" << endl;
        cout << "5. Parodyti visa uzsakymo ataskaita" << endl;
        cout << "6. Issaugoti visa ataskaita i faila" << endl;
        cout << "7. Iseiti" << endl;
        cout << "Jusu pasirinkimas: ";
        cin >> pasirinkimas;
        cout << endl;

        if (pasirinkimas == "1")
        {
            spausdintiLentele(cout, kategorijos, pavadinimai, kainos, kiekiai, n, "");
        }
        else if (pasirinkimas == "2")
        {
            rodytiKategorija(kategorijos, pavadinimai, kainos, kiekiai, n);
        }
        else if (pasirinkimas == "3")
        {
            spausdintiSumas(cout, kainos, kiekiai, n);
        }
        else if (pasirinkimas == "4")
        {
            spausdintiKategorijuSumas(cout, kategorijos, kainos, kiekiai, n);
        }
        else if (pasirinkimas == "5")
        {
            spausdintiAtaskaita(cout, kategorijos, pavadinimai, kainos, kiekiai, n);
        }
        else if (pasirinkimas == "6")
        {
            if (issaugotiAtaskaita(kategorijos, pavadinimai, kainos, kiekiai, n) == true)
            {
                cout << "Ataskaita issaugota faile ataskaita.txt" << endl;
            }
        }
        else if (pasirinkimas != "7")
        {
            cout << "Neteisingas pasirinkimas, bandykite dar karta." << endl;
        }

    } while (pasirinkimas != "7");

    return 0;
}

// duomenu nuskaitymas
bool nuskaitytiDuomenis(string kategorijos[], string pavadinimai[], double kainos[], int kiekiai[], int &n)
{
    ifstream fin;
    fin.open("uzsakymas.txt");

    if (!fin.is_open())
    {
        cout << "Klaida: nepavyko atidaryti failo uzsakymas.txt" << endl;
        return false;
    }

    fin >> n;
    if (fin.fail() || n < 1 || n > MAX_PREKIU)
    {
        cout << "Klaida: irasu skaicius turi buti nuo 1 iki " << MAX_PREKIU << endl;
        return false;
    }

    string likutis;
    getline(fin, likutis);

    for (int i = 0; i < n; i++)
    {
        char kabliataskis;

        getline(fin, kategorijos[i], ';');
        getline(fin, pavadinimai[i], ';');
        fin >> kainos[i] >> kabliataskis >> kiekiai[i];

        if (fin.fail())
        {
            cout << "Klaida: truksta duomenu arba netinkami skaiciai " << i + 1 << " irase" << endl;
            return false;
        }

        getline(fin, likutis);

        bool blogai = false;

        if (kabliataskis != ';')
            blogai = true;
        if (likutis != "" && likutis != "\r")
            blogai = true;
        if (kainos[i] <= 0 || kiekiai[i] <= 0)
            blogai = true;
        if (kategorijos[i] != "Dviraciai" && kategorijos[i] != "Dalys" && kategorijos[i] != "Aksesuarai")
            blogai = true;

        if (blogai == true)
        {
            cout << "Klaida: netinkami duomenys " << i + 1 << " irase" << endl;
            return false;
        }
    }

    return true;
}

// skaiciavimai
double eilutesSuma(double kaina, int kiekis)
{
    double suma = kaina * kiekis;
    return suma;
}

double nuolaida(double suma, int kiekis)
{
    double nuol = 0;
    if (kiekis >= 10)
    {
        nuol = suma * 0.1;
    }
    return nuol;
}

double visaSuma(double kainos[], int kiekiai[], int n)
{
    double suma = 0;
    for (int i = 0; i < n; i++)
    {
        suma = suma + eilutesSuma(kainos[i], kiekiai[i]);
    }
    return suma;
}

double visaNuolaida(double kainos[], int kiekiai[], int n)
{
    double suma = 0;
    for (int i = 0; i < n; i++)
    {
        double s = eilutesSuma(kainos[i], kiekiai[i]);
        suma = suma + nuolaida(s, kiekiai[i]);
    }
    return suma;
}

double kategorijosSuma(string kategorijos[], double kainos[], int kiekiai[], int n, string kategorija)
{
    double suma = 0;
    for (int i = 0; i < n; i++)
    {
        if (kategorijos[i] == kategorija)
        {
            double s = eilutesSuma(kainos[i], kiekiai[i]);
            suma = suma + (s - nuolaida(s, kiekiai[i]));
        }
    }
    return suma;
}

// isvedimas i ekrana ir faila
int spausdintiLentele(ostream &out, string kategorijos[], string pavadinimai[], double kainos[], int kiekiai[], int n, string kategorija)
{
    int kiek = 0;

    out << fixed << setprecision(2);

    out << left << setw(12) << "Kategorija";
    out << setw(48) << "Pavadinimas";
    out << right << setw(9) << "Kaina";
    out << setw(8) << "Kiekis";
    out << setw(11) << "Suma";
    out << setw(10) << "Nuolaida";
    out << setw(11) << "Moketi" << endl;

    for (int i = 0; i < n; i++)
    {
        if (kategorija == "" || kategorijos[i] == kategorija)
        {
            double suma = eilutesSuma(kainos[i], kiekiai[i]);
            double nuol = nuolaida(suma, kiekiai[i]);

            out << left << setw(12) << kategorijos[i];
            out << setw(48) << pavadinimai[i];
            out << right << setw(9) << kainos[i];
            out << setw(8) << kiekiai[i];
            out << setw(11) << suma;
            out << setw(10) << nuol;
            out << setw(11) << suma - nuol << endl;

            kiek++;
        }
    }

    return kiek;
}

void spausdintiSumas(ostream &out, double kainos[], int kiekiai[], int n)
{
    double suma = visaSuma(kainos, kiekiai, n);
    double nuol = visaNuolaida(kainos, kiekiai, n);

    out << fixed << setprecision(2);
    out << "Suma pries nuolaidas: " << suma << " Eur" << endl;
    out << "Nuolaidu suma: " << nuol << " Eur" << endl;
    out << "Moketina suma: " << suma - nuol << " Eur" << endl;
}

void spausdintiKategorijuSumas(ostream &out, string kategorijos[], double kainos[], int kiekiai[], int n)
{
    out << fixed << setprecision(2);
    out << "Dviraciai: " << kategorijosSuma(kategorijos, kainos, kiekiai, n, "Dviraciai") << " Eur" << endl;
    out << "Dalys: " << kategorijosSuma(kategorijos, kainos, kiekiai, n, "Dalys") << " Eur" << endl;
    out << "Aksesuarai: " << kategorijosSuma(kategorijos, kainos, kiekiai, n, "Aksesuarai") << " Eur" << endl;
}

void spausdintiAtaskaita(ostream &out, string kategorijos[], string pavadinimai[], double kainos[], int kiekiai[], int n)
{
    out << "UZSAKYMO ATASKAITA" << endl << endl;

    spausdintiLentele(out, kategorijos, pavadinimai, kainos, kiekiai, n, "");

    out << endl << "Viso uzsakymo sumos:" << endl;
    spausdintiSumas(out, kainos, kiekiai, n);

    out << endl << "Sumos pagal kategorijas:" << endl;
    spausdintiKategorijuSumas(out, kategorijos, kainos, kiekiai, n);
}

bool issaugotiAtaskaita(string kategorijos[], string pavadinimai[], double kainos[], int kiekiai[], int n)
{
    ofstream fout;
    fout.open("ataskaita.txt");

    if (!fout.is_open())
    {
        cout << "Klaida: nepavyko sukurti failo ataskaita.txt" << endl;
        return false;
    }

    spausdintiAtaskaita(fout, kategorijos, pavadinimai, kainos, kiekiai, n);
    fout.close();

    if (fout.fail())
    {
        cout << "Klaida: nepavyko irasyti i faila ataskaita.txt" << endl;
        return false;
    }

    return true;
}

// kategorijos pasirinkimas
void rodytiKategorija(string kategorijos[], string pavadinimai[], double kainos[], int kiekiai[], int n)
{
    string pasirinkimas;
    string kategorija = "";

    while (kategorija == "")
    {
        cout << "1 - Dviraciai, 2 - Dalys, 3 - Aksesuarai" << endl;
        cout << "Pasirinkite kategorija: ";
        cin >> pasirinkimas;

        if (pasirinkimas == "1")
            kategorija = "Dviraciai";
        else if (pasirinkimas == "2")
            kategorija = "Dalys";
        else if (pasirinkimas == "3")
            kategorija = "Aksesuarai";
        else
            cout << "Neteisingas pasirinkimas, bandykite dar karta." << endl;
    }

    int kiek = spausdintiLentele(cout, kategorijos, pavadinimai, kainos, kiekiai, n, kategorija);
    if (kiek == 0)
    {
        cout << "Sios kategorijos prekiu uzsakyme nera." << endl;
    }

    cout << "Kategorijos moketina suma: " << kategorijosSuma(kategorijos, kainos, kiekiai, n, kategorija) << " Eur" << endl;
}