#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <map>

using namespace std;

int main()
{
    std::vector<int> getallen; // betere array
    std::map<int, int> frequenties; // houd het aantal voorkomen (frequenties) van een getal bij
    int getal;
    cout << "Hallo, bezoek www.winnetrie.be voor fun en cool stuff" << endl;
    std::ifstream bestand("input2.txt"); //bestand openen, nee ik doe geen checks (geen zin)
    //std::ifstream bestand("input.txt"); //deel 1
    cout << bestand.is_open() << endl;
    while (bestand >> getal){

        getallen.push_back(getal);//het getal wegschrijven in de vector
        frequenties[getal]++; // het huidige getal-aantal(van dat getal) verhogen met 1

    }
    //deel 1
    //int frequentie1 = 0;
    //int frequentie2 = 0;
    //int frequentie3 = 0;

    int frequentie1 = INT_MAX;
    int frequentie2 = INT_MAX;
    int frequentie3 = INT_MAX;

    int nummer1 = 0;
    int nummer2 = 0;
    int nummer3 = 0;

    for (auto element : frequenties){

        if (element.second < frequentie1) //if (element.second > frequentie1)
        {
            nummer3 = nummer2;
            frequentie3 = frequentie2;

            nummer2 = nummer1;
            frequentie2 = frequentie1;

            nummer1 = element.first;
            frequentie1 = element.second;
        }
        else if (element.second < frequentie2) //else if (element.second > frequentie2)
        {
            nummer3 = nummer2;
            frequentie3 = frequentie2;

            nummer2 = element.first;
            frequentie2 = element.second;
        }
        else if (element.second < frequentie3) //else if (element.second > frequentie3)
        {
            nummer3 = element.first;
            frequentie3 = element.second;
        }

    }
    cout << (nummer1 * nummer2 * nummer3) << endl;

    return 0;
}
