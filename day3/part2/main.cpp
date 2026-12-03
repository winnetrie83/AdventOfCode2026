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

    while (getline(bestand, lijn)){
        grid.push_back(lijn);
    }

    int hoogte = grid.size();
    int breedte = grid[0].size();
    int aantal = 0;

    for (int y = 0; y < hoogte; y++){
        for (int x = 0; x < breedte; x++){

            if (grid[y][x] == '#'){

                for (int dx = 1; x + dx < breedte; dx++){
                    for (int dy = 0; y + dy + dx < hoogte && x - dy >= 0; dy++){

                        if (grid[y + dy][x + dx] == '#' &&
                            grid[y + dx][x - dy] == '#' &&
                            grid[y + dx + dy][x + dx - dy] == '#'){

                            aantal++;
                        }
                    }
                }
            }
        }
    }

    cout << aantal << endl;
}