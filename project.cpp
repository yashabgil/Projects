#include <iostream>
using namespace std;

// Function prototypes
long long nextRandom(long long &state);
long long rnd(long long &state, long long lo, long long hi);
long long startPart(long long &state, long long ID, int p);
long long addSig(long long &S, long long x);

void runPart0(long long ID, int p[], long long &P0);
void runPart1(long long ID, int N, long long &P1);
int getTypeNumber(char type);

// Main function
int main() {
    long long ID;
    int p[13];
    long long P0 = 0;
    long long P1 = 0;

    cout << "Enter your last six CMS ID digits: ";
    cin >> ID;

    if (ID < 0 || ID > 999999) {
        cout << "Invalid ID!" << endl;
        return 0;
    }

    runPart0(ID, p, P0);

    cout << "\nP0 SIGNATURE = " << P0 << endl;

    runPart1(ID, p[0], P1);

    return 0;
}

// Generates the next pseudo-random number
long long nextRandom(long long &state) {
    state = (state * 48271) % 2147483647;
    return state;
}

// Generates a random number within the given range
long long rnd(long long &state, long long lo, long long hi) {
    return lo + nextRandom(state) % (hi - lo + 1);
}

// Initializes the generator for a particular part
long long startPart(long long &state, long long ID, int p) {
    state = ID * 10 + p;

    for (int i = 0; i < 10; i++) {
        nextRandom(state);
    }

    return state;
}

// Adds one number to the running signature
long long addSig(long long &S, long long x) {
    S = (S * 31 + x) % 1000000007;
    return S;
}

// Calculates all 13 personal parameters
void runPart0(long long ID, int p[], long long &P0) {
    p[0] = 12 + ID % 7;
    p[1] = 40 + ID % 31;
    p[2] = ID % 2;
    p[3] = 10 + ID % 6;
    p[4] = 12000 + 500 * (ID % 13);
    p[5] = 12 + ID % 5;
    p[6] = 16 + (ID / 10) % 7;
    p[7] = 5 + (ID / 100) % 3;
    p[8] = ID % 8;
    p[9] = 2 + (ID / 1000) % 3;
    p[10] = 3 + (ID / 10000) % 4;
    p[11] = 6 + (ID / 7) % 3;
    p[12] = 20 + ID % 11;

    cout << "\n========== PART 0 ==========\n";
    cout << "N   = " << p[0] << endl;
    cout << "PCT = " << p[1] << endl;
    cout << "VAR = " << p[2] << endl;
    cout << "M   = " << p[3] << endl;
    cout << "Q   = " << p[4] << endl;
    cout << "R   = " << p[5] << endl;
    cout << "C   = " << p[6] << endl;
    cout << "SM  = " << p[7] << endl;
    cout << "DIR = " << p[8] << endl;
    cout << "KW  = " << p[9] << endl;
    cout << "KB  = " << p[10] << endl;
    cout << "NR  = " << p[11] << endl;
    cout << "K   = " << p[12] << endl;

    P0 = 0;

    for (int i = 0; i < 13; i++) {
        addSig(P0, p[i]);
    }
}

// Converts a type letter into its signature number
int getTypeNumber(char type) {
    if (type == 'H')
        return 1;
    else if (type == 'S')
        return 2;
    else if (type == 'R')
        return 3;
    else
        return 4;
}

// Generates the mohallas for Part 1
void runPart1(long long ID, int N, long long &P1) {
    long long state;

    int size[20];
    int LR[20], LC[20];
    long long demand[20];

    char type[20];
    char codes[20][7];

    int countH = 0, countS = 0;
    int countR = 0, countF = 0;

    long long totalH = 0, totalS = 0;
    long long totalR = 0, totalF = 0;
    long long D = 0;

    startPart(state, ID, 1);

    for (int i = 0; i < N; i++) {

        // Step 1: Generate the mohalla type
        int t = rnd(state, 1, 100);

        if (t <= 8) {
            type[i] = 'H';
        }
        else if (t <= 20) {
            type[i] = 'S';
        }
        else if (t <= 40) {
            type[i] = 'F';
        }
        else {
            type[i] = 'R';
        }

        // Step 2: Generate the size
        if (type[i] == 'H')
            size[i] = rnd(state, 50, 400);
        else if (type[i] == 'S')
            size[i] = rnd(state, 200, 1500);
        else if (type[i] == 'F')
            size[i] = rnd(state, 5, 60);
        else
            size[i] = rnd(state, 300, 6000);

        // Step 3: Generate a unique code
        bool duplicate;

        do {
            codes[i][0] = 'A' + rnd(state, 0, 25);
            codes[i][1] = 'A' + rnd(state, 0, 25);
            codes[i][2] = '-';

            int num = rnd(state, 100, 999);

            codes[i][3] = num / 100 + '0';
            codes[i][4] = (num / 10) % 10 + '0';
            codes[i][5] = num % 10 + '0';
            codes[i][6] = '\0';

            duplicate = false;

            for (int j = 0; j < i; j++) {
                bool same = true;

                for (int k = 0; k < 6; k++) {
                    if (codes[i][k] != codes[j][k]) {
                        same = false;
                        break;
                    }
                }

                if (same) {
                    duplicate = true;
                    break;
                }
            }

        } while (duplicate);

        // Step 4: Generate the location
        LR[i] = rnd(state, 0, 99);
        LC[i] = rnd(state, 0, 99);

        // Calculate daily water demand
        if (type[i] == 'H')
            demand[i] = (long long)size[i] * 120;
        else if (type[i] == 'S')
            demand[i] = (long long)size[i] * 20;
        else if (type[i] == 'R')
            demand[i] = (long long)size[i] * 75;
        else
            demand[i] = (long long)size[i] * 3000;

        D += demand[i];

        // Count mohallas and demand by type
        if (type[i] == 'H') {
            countH++;
            totalH += demand[i];
        }
        else if (type[i] == 'S') {
            countS++;
            totalS += demand[i];
        }
        else if (type[i] == 'R') {
            countR++;
            totalR += demand[i];
        }
        else {
            countF++;
            totalF += demand[i];
        }
    }

    // Display all mohallas
    cout << "\n========== PART 1 ==========\n";
    cout << "No.  Code   Type  Size  Demand  Location\n";

    for (int i = 0; i < N; i++) {
        cout << i + 1 << "    "
             << codes[i] << "   "
             << type[i] << "     "
             << size[i] << "   "
             << demand[i] << "   ("
             << LR[i] << ", " << LC[i] << ")\n";
    }

    cout << "\nType totals:\n";
    cout << "H: " << countH << " mohallas, demand = " << totalH << endl;
    cout << "S: " << countS << " mohallas, demand = " << totalS << endl;
    cout << "R: " << countR << " mohallas, demand = " << totalR << endl;
    cout << "F: " << countF << " mohallas, demand = " << totalF << endl;

    cout << "\nTotal demand D = " << D << endl;

    // Calculate Part 1 signature
    P1 = 0;

    for (int i = 0; i < N; i++) {
        addSig(P1, getTypeNumber(type[i]));
        addSig(P1, size[i]);

        for (int j = 0; j < 6; j++) {
            addSig(P1, (int)codes[i][j]);
        }

        addSig(P1, LR[i]);
        addSig(P1, LC[i]);
        addSig(P1, demand[i]);
    }

    addSig(P1, D);

    cout << "P1 SIGNATURE = " << P1 << endl;
}
