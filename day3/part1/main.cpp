#include <iostream>
#include <fstream>
#include <string>
#include <vector>

using namespace std;

int main()
{
    cout << "Hello World!" << endl;

    ifstream bestand("input.txt");

    vector<string> grid;
    string lijn;

    // Bestand lijn per lijn inlezen
    while (getline(bestand, lijn)){
        grid.push_back(lijn);
    }

    int hoogte = grid.size(); //het aantal strings bepalen (kolommen)
    int breedte = grid[0].size(); //het aantal rijen bepalen
    int aantalVierkanten = 0;

    // Alle posities in het grid doorlopen
    for (int y = 0; y < hoogte; y++){
        for (int x = 0; x < breedte; x++){

            if (grid[y][x] == '#'){

                // Alle mogelijke groottes controleren
                for (int d = 1; x + d < breedte && y + d < hoogte; d++){

                    // De overige drie hoekpunten controleren
                    if (grid[y][x + d] == '#' &&
                        grid[y + d][x] == '#' &&
                        grid[y + d][x + d] == '#'){

                        aantalVierkanten++;
                    }
                }
            }
        }
    }

    cout << aantalVierkanten << endl;

    return 0;
}
