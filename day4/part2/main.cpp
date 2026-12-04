#include <iostream>
#include <fstream>
#include <string>

using namespace std;

//voor deze puzzel zijn meerdere juiste barcodes mogelijk
//dit is echter niet het doel van deze puzzel

int berekenPatroonLengte(string barcode);

int main()
{
    cout << "Hello World!" << endl;

    //Note to myself: Niet vergeten om de working directory aan te passen!
    //Ik vergeet dit telkens opnieuw....
    //Working directory word standaard uitgevoerd in de "build" map.
    ifstream bestand("input.txt");
    if (!bestand.is_open())
    {
        cout << "Kan input.txt niet openen! Working directory?" << endl;
        return 1;
    }

    string regel;
    string barcode;
    int totaal = 0;

    while (bestand >> regel){
        // de operator >> negeert automatisch witruimte wat deze puzzel
        //nog makkelijker maakt dan de vorige

        barcode += regel;
    }

    totaal = berekenPatroonLengte(barcode);
    cout << "Aantal instructies = " << totaal << endl;


    return 0;
}

//zelde functie kan gebruikt worden voor deel 2 van de puzzel
int berekenPatroonLengte(string barcode)
{
    //de modulo operator is hier de ideale manier (naar mijn weten) om te gebruiken.
    for (int lengte = 1; lengte <= barcode.size(); lengte++)
    {
        string patroon(lengte, '?');
        bool geldig = true;

        for (int i = 0; i < barcode.size(); i++)
        {
            if (barcode[i] == '?')
                continue;

            int index = i % lengte;

            if (patroon[index] == '?')
            {
                patroon[index] = barcode[i];
            }
            else if (patroon[index] != barcode[i])
            {
                //op het moment dat er een conflict is (niet gelijk aan) is ons huidig patroon niet geldig en
                //dus breken we uit deze for loop en starten we met de volgende patroon iteratie.
                geldig = false;
                break;
            }
        }
        //Als we de hele barcode size zijn doorlopen zonder conflict hebben we een geldig patroon
        if (geldig)
            return lengte;
    }

    return barcode.size(); //in principe word deze nooit bereikt, maar diend als placeholder (fallback).
}