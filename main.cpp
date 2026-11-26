#include <iostream>
#include <fstream>
#include <string>

using namespace std;

const int MAX_PREKIU = 100;

// funkciju prototipai
bool nuskaitytiDuomenis(string kategorijos[], string pavadinimai[], double kainos[], int kiekiai[], int &n);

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

    cout << "Nuskaityta prekiu: " << n << endl;
    for (int i = 0; i < n; i++)
    {
        cout << kategorijos[i] << " | " << pavadinimai[i] << " | " << kainos[i] << " | " << kiekiai[i] << endl;
    }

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