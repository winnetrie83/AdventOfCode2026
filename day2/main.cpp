#include <iostream>
#include <fstream>
#include <string>

using namespace std;

int berekenAfstand(char startpunt, char bestemming);

int main(){
    cout << "Hello World!" << endl;
    ifstream bestand("input.txt");
    char startpositie = 'r';
    char eindpositie;
    char letter;
    int totale_afstand = 0;

    //deel 2 code
    int frequenties[6] = {0};
    string route = "roygbv";
    string langste_route = "rvbgyo"; //omdraaien

    while (bestand >> letter){
        frequenties[route.find(letter)] ++; //frequenties van elke waypoint opslaan
    }

    for (char bestemming : langste_route){
        int aantal = frequenties[route.find(bestemming)];
        for (int i = 0; i < aantal; i++){

            int tijdelijke_afstand = berekenAfstand(startpositie, bestemming);
            cout << "De robot legt " << tijdelijke_afstand << " afstand af." << endl;
            totale_afstand = totale_afstand + tijdelijke_afstand;
            startpositie = bestemming;
        }
    }
    // einde deel 2 code

    //begin deel 1
    /*
    while (bestand >> letter){
        eindpositie = letter;
        int tijdelijke_afstand = berekenAfstand(startpositie, eindpositie);
        cout << "De robot legt " << tijdelijke_afstand << " afstand af." << endl;
        totale_afstand = totale_afstand + tijdelijke_afstand;
        startpositie = eindpositie;
    }

    */
    //einde deel 1
    cout << "De robot legde een totale afstand af van : " << totale_afstand << endl;

    return 0;
}

int berekenAfstand(char startpunt, char bestemming){

    string route = "roygbv";
    int route_lengte = route.length();
    int startindex = route.find(startpunt);
    int bestemmingindex = route.find(bestemming);

    int afstand = 0;

    afstand = (bestemmingindex - startindex + route_lengte) % route_lengte;
    if (afstand == 0){
        afstand = route_lengte;
    }
    return afstand;
}