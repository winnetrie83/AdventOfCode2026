#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <map>
#include <set>
#include <queue>

using namespace std;

struct Punt{
    int x;
    int y;
};

map<int, int> berekenAfstanden( const map<int, set<int>>& lampen, int start);

Punt berekenPositie(int id, int zijde, const map<int, int>& afstandA, const map<int, int>& afstandB);

void berekenAbsolutePositie(Punt p1, Punt p2, Punt p3, Punt doel);


int main()
{
    cout << "Hello World!" << endl;
    ifstream bestand("input.txt");

    map<int, set<int>> lampen;
    string regel;

    // Alle lampen en verbindingen inlezen
    while (getline(bestand, regel)){

        for (char &teken : regel){
            if (teken == '-' || teken == ','){
                teken = ' ';
            }
        }

        stringstream gegevens(regel);

        int lamp;
        int verbinding;

        if (!(gegevens >> lamp)){
            continue;
        }

        while (gegevens >> verbinding){
            lampen[lamp].insert(verbinding);
            lampen[verbinding].insert(lamp);
        }
    }

    if (lampen.empty()){
        return 1;
    }

    // Zoek de eerste hoek
    int hoekA = 0;
    bool gevonden = false;

    for (auto &lamp : lampen){ //zonder auto was het dit: for(pair<const int, set<int>> &lamp : lampen)
        if (lamp.second.size() == 2){
            hoekA = lamp.first;
            gevonden = true;
            break;
        }
    }

    if (!gevonden){
        return 1;
    }

    // Bereken alle afstanden vanuit hoek A
    map<int, int> afstandA = berekenAfstanden(lampen, hoekA);

    // Zoek de dichtstbijzijnde andere hoek
    int hoekB = hoekA;
    int zijde = 0;

    for (auto &lamp : lampen){

        if (lamp.second.size() == 2 && lamp.first != hoekA){

            int afstand = afstandA.at(lamp.first);

            if (hoekB == hoekA || afstand < zijde){
                hoekB = lamp.first;
                zijde = afstand;
            }
        }
    }

    // Bereken alle afstanden vanuit hoek B
    map<int, int> afstandB = berekenAfstanden(lampen, hoekB);

    // Bereken de relatieve coördinaten
    Punt p1 = berekenPositie(1, zijde, afstandA, afstandB);
    Punt p2 = berekenPositie(2, zijde, afstandA, afstandB);
    Punt p3 = berekenPositie(3, zijde, afstandA, afstandB);
    Punt doel = berekenPositie(2026, zijde, afstandA, afstandB);

    // Bereken het uiteindelijke antwoord
    berekenAbsolutePositie(p1, p2, p3, doel);

    return 0;
}


// breedte-eerst zoeken
map<int, int> berekenAfstanden(const map<int, set<int>>& lampen, int start){
    map<int, int> afstanden;
    queue<int> wachtrij; //Wat eerst ingaat, komt als eerst er weer uit

    afstanden[start] = 0;
    wachtrij.push(start);

    while (!wachtrij.empty()){

        int huidige = wachtrij.front(); //lees het voorste getal
        wachtrij.pop(); //verwijder het voorste getal
        //Dit zou normaal correct moeten werken, we checken al in de while of de wachtrij niet leeg is.

        for (int buur : lampen.at(huidige)){

            // Is deze lamp nog niet bezocht?
            if (afstanden.count(buur) == 0){

                afstanden[buur] = afstanden[huidige] + 1;
                wachtrij.push(buur);
            }
        }
    }

    return afstanden;
}

// Bereken relatieve X- en Y-coördinaten
Punt berekenPositie(int id, int zijde, const map<int, int>& afstandA, const map<int, int>& afstandB){

    Punt positie;
    positie.x = (afstandA.at(id) - afstandB.at(id) + zijde) / 2;
    positie.y = afstandA.at(id) - positie.x;
    return positie;
}


// Corrigeer rotatie, spiegeling en verplaatsing
void berekenAbsolutePositie(Punt p1, Punt p2, Punt p3, Punt doel){

    // Relatieve vectoren vanuit lamp 1
    int ax = p2.x - p1.x;
    int ay = p2.y - p1.y;

    int bx = p3.x - p1.x;
    int by = p3.y - p1.y;

    int dx = doel.x - p1.x;
    int dy = doel.y - p1.y;

    // Determinant
    double determinant = ax * by - ay * bx;

    if (determinant == 0){
        return;
    }

    double alpha = (dx * by - dy * bx) / determinant;
    double beta  = (ax * dy - ay * dx) / determinant;

    // Gebruik de absolute coördinaten uit de opdracht
    double x = 47 + alpha * (29 - 47) + beta  * (56 - 47);
    double y = 30 + alpha * (59 - 30) + beta  * (35 - 30);

    cout << x << "," << y << endl;
}

