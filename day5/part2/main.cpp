#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <set>

using namespace std;

int drukKnop(int waarde, string knop);

int main()
{
    cout << "Hello World!" << endl;

    ifstream bestand("input.txt");
    vector<string> knoppen;
    set<int> getallen = {0};
    string knop;
    int totaal = 0;

    // Alle knoppen inlezen
    while (bestand >> knop){

        // Verwijder de vierkante haakjes
        knop = knop.substr(1, knop.size() - 2);
        knoppen.push_back(knop);
    }

    bool gewijzigd = true;

    while (gewijzigd){

        set<int> nieuweGetallen = getallen;
        for (int waarde : getallen){
            for (string knop : knoppen){
                int resultaat = drukKnop(waarde, knop);
                // Maximaal 4 cijfers toegestaan
                if (resultaat <= 9999){

                    nieuweGetallen.insert(resultaat);
                }
            }
        }

        // Controleren of er nieuwe getallen zijn bijgekomen
        gewijzigd = nieuweGetallen.size() > getallen.size();

        getallen = nieuweGetallen;
    }

    // Alle unieke getallen optellen
    for (int waarde : getallen){

        totaal += waarde;
    }

    cout << "Antwoord = " << totaal << endl;

    return 0;
}

int drukKnop(int waarde, string knop){
    // Vermenigvuldigen
    if (knop[0] == '*'){

        return waarde * stoi(knop.substr(1)); //Van string naar Integer omzetten met stoi(). Leuk woord STOI !
    }

    // Delen
    if (knop[0] == '/'){

        return waarde / stoi(knop.substr(1));
    }

    // Laatste cijfer verwijderen
    if (knop == "bksp"){

        return waarde / 10;
    }

    // Omzetten naar octale notatie
    if (knop == "oct"){

        int resultaat = 0;
        int positie = 1; //voor eenheden, tientallen, hondertallen, etc etc

        while (waarde > 0){

            resultaat += (waarde % 8) * positie;
            waarde /= 8;
            positie *= 10;
        }
        return resultaat;
    }

    // Cijfers vervangen
    size_t pijl = knop.find("->");

    if (pijl != string::npos){

        string A = knop.substr(0, pijl);
        string B = knop.substr(pijl + 2);
        string tekst = to_string(waarde);
        size_t positie = tekst.find(A);

        while (positie != string::npos){
            tekst.replace(positie, A.size(), B);
            positie = tekst.find(A, positie + B.size());
        }

        return stoi(tekst);
    }

    // Anders gewoon cijfers toevoegen
    return stoi(to_string(waarde) + knop);
}

