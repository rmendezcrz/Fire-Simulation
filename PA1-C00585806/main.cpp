#include <iostream>
#include <sstream>
#include <string>
using namespace std;

/* This function initializes the first version of the forest environment. It sets each cell as either a tree cell, a
 * fire cell, or an empty cell depending on the chance of each cell occurring.
 *
 * Parameters:
 *      int forestArr[] - forest array
 *      int n - number of rows and columns
 *      int prob - initial fire probability
 *
 * Return: returns nothing
*/
void initializeForest(int forestArr[], int n, int prob) {
    for (int i = 0; i < n * n; i++) {
        int treeProb = rand() % 100;
        if (treeProb < 80) {
            forestArr[i] = 1;
            int fireProb = rand() % 100;
            if (fireProb < prob) {
                forestArr[i] = 2;
            }
        } else {
            forestArr[i] = 0;
        }
    }
}

/* This function prints the forest environment by using the current version of forestArr as a reference. This function
 * prints the forest's border fences and the current cell states of the forest.
 *
 * Parameters:
 *      const int forestArr[] - used as a reference to determine if the cell is empty, a tree cell, a fire cell, and an
 *                              ash cell. Hence, why it is declared as a constant.
 *      int N - number of rows and columns used as the upper limit for each loop
 *
 * Return: returns nothing.
 */
void printForest(const int forestArr[],int N) {
    for (int i = 0; i < (3 * N) + 2; i++) {
        cout << "-";
    }
    cout << endl;

    for (int row = 0; row < N; row++) {
        cout << "|";
        for (int col = 0; col < N; col++) {
            if (forestArr[row * N + col] == 0) {
                cout << " " << ' ' << " ";
            } else if (forestArr[row * N + col] == 1){
                cout << " " << 'T' << " ";
            } else if (forestArr[row * N + col] == 2) {
                cout << " " << '~' << " ";
            } else if (forestArr[row * N + col] == 3) {
                cout << " " << '#' << " ";
            }
        }
        cout << "|" << endl;
    }
    for (int i = 0; i < (3 * N) + 2; i++) {
        cout << "-";
    }
    cout << endl;
    cout << endl;
}

/* This function deals with changing the current states of each cell. If a cell is an empty cell it remains empty, if it
 * is a fire cell it turns into an ash cell, and if it is an ash cell it turns into an empty cell. For a tree cell, it
 * first checks if it has a fire or ash neighbor. If it does have a fire neighbor then the tree cell will turn into a
 * fire cell given the chance. If it only has an ash cell, then it will turn into a fire neighbor given the chance.
 * This function first checks the cell position in the following order: first it checks if it is a corner cell and what
 * type of corner cell it is, then it checks if it is an edge cell and what type of edge cell it is, and finally it
 * checks if it is an interior cell. At the end, the original forest array gets set to the new forest array, the one
 * with the updated values, so it includes the new changes. The new forest array gets declared and initialized with the
 * same size as the original forest array at the beginning of the function and is where the new values are set to.
 *
 * Parameters:
 *      int*& forestArr - reference to the forest environment
 *      int N - number of rows and columns used as the upper limit for each loop
 *
 * Return: returns nothing.
 */
void spreadFire(int*& forestArr, int N, int spreadProb) {
    int* newForestArr = new int[N * N];
    for (int row = 0; row < N; row++) {
        for (int col = 0; col < N; col++) {
            int fireProb = rand() % 100;
            if (row == 0 && col == 0) { // top left corner
                if (forestArr[row * N + col] == 0) {
                    newForestArr[row * N + col] = 0;
                } else if (forestArr[row * N + col] == 2) {
                    newForestArr[row * N + col] = 3;
                } else if (forestArr[row * N + col] == 3) {
                    newForestArr[row * N + col] = 0;
                } else if (forestArr[row * N + col] == 1) {
                    if (forestArr[row*N+col+1] == 2 || forestArr[(row+1)*N+col] == 2 || forestArr[(row+1)*N+col+1] == 2) {
                        if (fireProb < spreadProb) {
                            newForestArr[row*N+col] = 2;
                        } else {
                            newForestArr[row*N+col] = 1;
                        }
                    } else if (forestArr[row*N+col+1] == 3 || forestArr[(row+1)*N+col] == 3 || forestArr[(row+1)*N+col+1] == 3) {
                        if (fireProb < (spreadProb/2)) {
                            newForestArr[row*N+col] = 2;
                        } else {
                            newForestArr[row*N+col] = 1;
                        }
                    } else {
                        newForestArr[row*N+col] = 1;
                    }
                }
            } else if (row == 0 && col == N-1) { // top right corner
                if (forestArr[row * N + col] == 0) {
                    newForestArr[row * N + col] = 0;
                } else if (forestArr[row * N + col] == 2) {
                    newForestArr[row * N + col] = 3;
                } else if (forestArr[row * N + col] == 3) {
                    newForestArr[row * N + col] = 0;
                } else if (forestArr[row * N + col] == 1) {
                    if (forestArr[row*N+col-1] == 2 || forestArr[(row+1)*N+col] == 2 || forestArr[(row+1)*N+col-1] == 2) {
                        if (fireProb < spreadProb) {
                            newForestArr[row*N+col] = 2;
                        } else {
                            newForestArr[row*N+col] = 1;
                        }
                    } else if (forestArr[row*N+col-1] == 3 || forestArr[(row+1)*N+col] == 3 || forestArr[(row+1)*N+col-1] == 3) {
                        if (fireProb < (spreadProb/2)) {
                            newForestArr[row*N+col] = 2;
                        } else {
                            newForestArr[row*N+col] = 1;
                        }
                    } else {
                        newForestArr[row*N+col] = 1;
                    }
                }
            } else if (row == N-1 && col == 0) { // bot left corner
                if (forestArr[row * N + col] == 0) {
                    newForestArr[row * N + col] = 0;
                } else if (forestArr[row * N + col] == 2) {
                    newForestArr[row * N + col] = 3;
                } else if (forestArr[row * N + col] == 3) {
                    newForestArr[row * N + col] = 0;
                } else if (forestArr[row * N + col] == 1) {
                    if (forestArr[row*N+col+1] == 2 || forestArr[(row-1)*N+col] == 2 || forestArr[(row-1)*N+col+1] == 2) {
                        if (fireProb < spreadProb) {
                            newForestArr[row*N+col] = 2;
                        } else {
                            newForestArr[row*N+col] = 1;
                        }
                    } else if (forestArr[row*N+col+1] == 3 || forestArr[(row-1)*N+col] == 3 || forestArr[(row-1)*N+col+1] == 3) {
                        if (fireProb < (spreadProb/2)) {
                            newForestArr[row*N+col] = 2;
                        } else {
                            newForestArr[row*N+col] = 1;
                        }
                    } else {
                        newForestArr[row*N+col] = 1;
                    }
                }
            } else if (row == N-1 && col == N-1) { // bot right corner
                if (forestArr[row * N + col] == 0) {
                    newForestArr[row * N + col] = 0;
                } else if (forestArr[row * N + col] == 2) {
                    newForestArr[row * N + col] = 3;
                } else if (forestArr[row * N + col] == 3) {
                    newForestArr[row * N + col] = 0;
                } else if (forestArr[row * N + col] == 1) {
                    if (forestArr[row*N+col-1] == 2 || forestArr[(row-1)*N+col] == 2 || forestArr[(row-1)*N+col-1] == 2) {
                        if (fireProb < spreadProb) {
                            newForestArr[row*N+col] = 2;
                        } else {
                            newForestArr[row*N+col] = 1;
                        }
                    } else if (forestArr[row*N+col-1] == 3 || forestArr[(row-1)*N+col] == 3 || forestArr[(row-1)*N+col-1] == 3) {
                        if (fireProb < (spreadProb/2)) {
                            newForestArr[row*N+col] = 2;
                        } else {
                            newForestArr[row*N+col] = 1;
                        }
                    } else {
                        newForestArr[row*N+col] = 1;
                    }
                }
            } else if (row == 0 && col > 0 && col < N-1) { // top edge
                if (forestArr[row * N + col] == 0) {
                    newForestArr[row * N + col] = 0;
                } else if (forestArr[row * N + col] == 2) {
                    newForestArr[row * N + col] = 3;
                } else if (forestArr[row * N + col] == 3) {
                    newForestArr[row * N + col] = 0;
                } else if (forestArr[row * N + col] == 1) {
                    if (forestArr[row*N+col-1] == 2 || forestArr[(row+1)*N+col-1] == 2 || forestArr[(row+1)*N+col] == 2 || forestArr[(row+1)*N+col+1] == 2 || forestArr[row*N+col+1] == 2) {
                        if (fireProb < spreadProb) {
                            newForestArr[row*N+col] = 2;
                        } else {
                            newForestArr[row*N+col] = 1;
                        }
                    } else if (forestArr[row*N+col-1] == 3 || forestArr[(row+1)*N+col-1] == 3 || forestArr[(row+1)*N+col] == 3 || forestArr[(row+1)*N+col+1] == 3 || forestArr[row*N+col+1] == 3) {
                        if (fireProb < (spreadProb/2)) {
                            newForestArr[row*N+col] = 2;
                        } else {
                            newForestArr[row*N+col] = 1;
                        }
                    } else {
                        newForestArr[row*N+col] = 1;
                    }
                }
            } else if (row == N-1 && col > 0 && col < N-1) { // bottom edge
                if (forestArr[row * N + col] == 0) {
                    newForestArr[row * N + col] = 0;
                } else if (forestArr[row * N + col] == 2) {
                    newForestArr[row * N + col] = 3;
                } else if (forestArr[row * N + col] == 3) {
                    newForestArr[row * N + col] = 0;
                } else if (forestArr[row * N + col] == 1) {
                    if (forestArr[row*N+col-1] == 2 || forestArr[(row-1)*N+col-1] == 2 || forestArr[(row-1)*N+col] == 2 || forestArr[(row-1)*N+col+1] == 2 || forestArr[row*N+col+1] == 2) {
                        if (fireProb < spreadProb) {
                            newForestArr[row*N+col] = 2;
                        } else {
                            newForestArr[row*N+col] = 1;
                        }
                    } else if (forestArr[row*N+col-1] == 3 || forestArr[(row-1)*N+col-1] == 3 || forestArr[(row-1)*N+col] == 3 || forestArr[(row-1)*N+col+1] == 3 || forestArr[row*N+col+1] == 3) {
                        if (fireProb < (spreadProb/2)) {
                            newForestArr[row*N+col] = 2;
                        } else {
                            newForestArr[row*N+col] = 1;
                        }
                    } else {
                        newForestArr[row*N+col] = 1;
                    }
                }
            } else if (col == 0 && row > 0 && row < N-1) { // left edge
                if (forestArr[row * N + col] == 0) {
                    newForestArr[row * N + col] = 0;
                } else if (forestArr[row * N + col] == 2) {
                    newForestArr[row * N + col] = 3;
                } else if (forestArr[row * N + col] == 3) {
                    newForestArr[row * N + col] = 0;
                } else if (forestArr[row * N + col] == 1) {
                    if (forestArr[(row-1)*N+col] == 2 || forestArr[(row-1)*N+col+1] == 2 || forestArr[row*N+col+1] == 2 || forestArr[(row+1)*N+col+1] == 2 || forestArr[(row+1)*N+col] == 2) {
                        if (fireProb < spreadProb) {
                            newForestArr[row*N+col] = 2;
                        } else {
                            newForestArr[row*N+col] = 1;
                        }
                    } else if (forestArr[(row-1)*N+col] == 3 || forestArr[(row-1)*N+col+1] == 3 || forestArr[row*N+col+1] == 3 || forestArr[(row+1)*N+col+1] == 3 || forestArr[(row+1)*N+col] == 3) {
                        if (fireProb < (spreadProb/2)) {
                            newForestArr[row*N+col] = 2;
                        } else {
                            newForestArr[row*N+col] = 1;
                        }
                    } else {
                        newForestArr[row*N+col] = 1;
                    }
                }
            } else if (col == N-1 && row > 0 && row < N-1) { // right edge
                if (forestArr[row * N + col] == 0) {
                    newForestArr[row * N + col] = 0;
                } else if (forestArr[row * N + col] == 2) {
                    newForestArr[row * N + col] = 3;
                } else if (forestArr[row * N + col] == 3) {
                    newForestArr[row * N + col] = 0;
                } else if (forestArr[row * N + col] == 1) {
                    if (forestArr[(row-1)*N+col] == 2 || forestArr[(row-1)*N+col-1] == 2 || forestArr[row*N+col-1] == 2 || forestArr[(row+1)*N+col-1] == 2 || forestArr[(row+1)*N+col] == 2) {
                        if (fireProb < spreadProb) {
                            newForestArr[row*N+col] = 2;
                        } else {
                            newForestArr[row*N+col] = 1;
                        }
                    } else if (forestArr[(row-1)*N+col] == 3 || forestArr[(row-1)*N+col-1] == 3 || forestArr[row*N+col-1] == 3 || forestArr[(row+1)*N+col-1] == 3 || forestArr[(row+1)*N+col] == 3) {
                        if (fireProb < (spreadProb/2)) {
                            newForestArr[row*N+col] = 2;
                        } else {
                            newForestArr[row*N+col] = 1;
                        }
                    } else {
                        newForestArr[row*N+col] = 1;
                    }
                }
            } else if (row > 0 && row < N-1 && col > 0 && col < N-1) { // interior cell
                if (forestArr[row * N + col] == 0) {
                    newForestArr[row * N + col] = 0;
                } else if (forestArr[row * N + col] == 2) {
                    newForestArr[row * N + col] = 3;
                } else if (forestArr[row * N + col] == 3) {
                    newForestArr[row * N + col] = 0;
                } else if (forestArr[row * N + col] == 1) {
                    if (forestArr[(row-1)*N+col] == 2 || forestArr[(row-1)*N+col-1] == 2 || forestArr[row*N+col-1] == 2 || forestArr[(row+1)*N+col-1] == 2 || forestArr[(row+1)*N+col] == 2 || forestArr[(row+1)*N+col+1] == 2 || forestArr[row*N+col+1] == 2 || forestArr[(row-1)*N+col+1] == 2) {
                        if (fireProb < spreadProb) {
                            newForestArr[row*N+col] = 2;
                        } else {
                            newForestArr[row*N+col] = 1;
                        }
                    } else if (forestArr[(row-1)*N+col] == 3 || forestArr[(row-1)*N+col-1] == 3 || forestArr[row*N+col-1] == 3 || forestArr[(row+1)*N+col-1] == 3 || forestArr[(row+1)*N+col] == 3 || forestArr[(row+1)*N+col+1] == 3 || forestArr[row*N+col+1] == 3 || forestArr[(row-1)*N+col+1] == 3) {
                        if (fireProb < (spreadProb/2)) {
                            newForestArr[row*N+col] = 2;
                        } else {
                            newForestArr[row*N+col] = 1;
                        }
                    } else {
                        newForestArr[row*N+col] = 1;
                    }
                }
            }
        }
    }
    forestArr = newForestArr;
}

/* This function checks to see if there are still fire or ash cells in the array. If they are it returns true, if there
 * isn't it returns false.
 *
 * Parameters:
 *      const int* forestArr - reference to the current forest array environment
 *      int N - number of rows and columns used as the upper limit of each loop
 *
 * Return: boolean value true or false.
 */
bool continueSimulation(const int* forestArr, int N) {
    for (int i = 0; i < N*N; i++) {
            if (forestArr[i] == 2 || forestArr[i] == 3) {
                return true;
            }
    }
    return false;
}


/* This is function main where the main variables and declared and initialized based on user input and where other
 * functions are called.
 *
 * Parameters: none
 *
 * Return: returns int
 */
int main() {
    int n;
    int fireProb;
    int spreadProb;
    cout << "Enter an integer in range [10, 30] for forest height/width: " << endl;;
    cin >> n;
    while (n < 10 || n > 30) {
        cout << "Invalid. Integer does not fall within the range [10, 30]. Try again." << endl;
        cout << "Enter an integer in range [10, 30] for forest height/width: " << endl;;
        cin >> n;
    }
    cout << "Enter an integer in range [10, 90] for initial fire probability: " << endl;;;;
    cin >> fireProb;
    while (fireProb < 10 || fireProb > 90) {
        cout << "Invalid. Integer does not fall within the range [10, 90]. Try again." << endl;
        cin >> fireProb;
    }
    cout << "Enter an integer in range [25, 100] for fire spread probability: " << endl;;;;
    cin >> spreadProb;
    while (spreadProb < 25 || spreadProb > 100) {
        cout << "Invalid. Integer does not fall within the range [25, 100]. Try again." << endl;
        cin >> spreadProb;
    }
    int* forestArr = new int[n * n];
    initializeForest(forestArr, n, fireProb);
    printForest(forestArr, n);
    spreadFire(forestArr, n, spreadProb);
    printForest(forestArr, n);
    int count = 2;
    while (continueSimulation(forestArr, n) == true) {
        spreadFire(forestArr, n, spreadProb);
        printForest(forestArr, n);
        count++;
    }

    cout << "Simulation complete after " << count << " steps." << endl;
    delete[] forestArr;
}