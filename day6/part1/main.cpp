#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <map>
#include <set>
#include <vector>

using namespace std;

int main()
{
    cout << "Hello World!" << endl;
    ifstream bestand("input.txt");

    map<int, set<int>> lampen;
    string regel;

    // Alle lampen en verbindingen inlezen
    while (getline(bestand, regel)){

        // Vervang streepjes en komma's door spaties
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

            // Verbindingen werken in beide richtingen
            lampen[lamp].insert(verbinding);
            lampen[verbinding].insert(lamp);
        }
    }

    // Blijf buitenranden verwijderen
    while (lampen.size() > 1){

        vector<int> buitenrand;

        // Zoek alle lampen aan de buitenrand
        for (auto &lamp : lampen){

            if (lamp.second.size() < 4){
                buitenrand.push_back(lamp.first);
            }
        }

        // Verwijder alle lampen van de buitenrand
        for (int id : buitenrand){

            // Verwijder de verbinding bij de buren
            for (int buur : lampen[id]){
                lampen[buur].erase(id);
            }

            // Verwijder de lamp zelf
            lampen.erase(id);
        }
    }

    // De overgebleven lamp is het middelpunt
    if (lampen.size() == 1){
        cout << "Middelste lamp: "
             << lampen.begin()->first << endl;
    }

    return 0;
}
