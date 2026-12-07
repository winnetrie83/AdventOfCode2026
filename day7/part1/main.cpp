#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>


using namespace std;

void berekenRelatief();
void berekenTussenpositie();

struct Locatie{

    string naam;
    int x = 0;
    int y = 0;
    bool gevonden = false;
};

int main()
{
    cout << "Hello World!" << endl;

    ifstream bestand("input.txt");
    vector<string> instructies;
    vector<Locatie> locaties;
    string instructie;
    while (getline(bestand, instructie)){

        instructies.push_back(instructie);
        stringstream ss(instructie); //leest enkel tot aan de eerste spatie.
        Locatie locatie;
        ss >> locatie.naam; //het eerste woord is de locatienaam, dus we slaan deze op in de vector.

        //de "is at" instructie kunnen we reeds uitvoeren, daarvoor hoeft niets berekend te worden.
        if (instructie.find(" is at ") != string::npos){

            string negeer;
            char komma;

            //we hadden al de naam uitgelezen, de string stream gaat dus verder daarna.
            //we lezen elk deel apart uit en we slaan enkel x en y op.
            ss >> negeer >> negeer >> locatie.x >> komma >> locatie.y;

            locatie.gevonden = true; //we zetten dit op true, want we hebben de locatie
        }

        locaties.push_back(locatie);

    }

    bool gewijzigd = true;
    while (gewijzigd){

        gewijzigd = false;

        for (int i=0; i < instructies.size(); i++){

            if (locaties[i].gevonden){
                continue; //we slaan deze over en gaan verder naar de volgende iteratie
            }
            if (instructies[i].find(" from ") != string::npos){

                stringstream ss(instructies[i]);
                string negeer;
                int x;
                int y;
                char komma;
                string referentie;

                ss << negeer << negeer << x << komma << y << negeer << referentie;

                for (int j; j < instructies.size(); j++){
                    if (locaties[j].naam == referentie && locaties[j].gevonden){
                        locaties[i].x = locaties[j].x + x;
                        locaties[i].y = locaties[j].y + y;
                        locaties[i].gevonden = true;
                        break;
                    }
                }

                //berekenRelatief();

            }
            else if (instructies[i].find(" between ") != string::npos){

                stringstream ss(instructies[i]);
                string negeer;
                string referentie1;
                string referentie2;

                ss << negeer << negeer << negeer << referentie1 << negeer << referentie2;

                //berekenTussenpositie();

            }
            //Als we een locatie hebben gevonden zetten we deze op true
            if (locaties[i].gevonden){
                gewijzigd = true;
            }
        }


    }


    return 0;
}
