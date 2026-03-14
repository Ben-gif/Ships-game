#include <string.h>
#include <iostream>

#define BOARDx 10
#define BOARDy 21

using namespace std;

#define AMOUNT 100


char checkInput(char player) {
    static int n = 0;
    char static NEXT_PLAYER;

    if (n % 2 == 0) {
        NEXT_PLAYER = 'A';
    }
    else {
        NEXT_PLAYER = 'B';
    }

    n++;

    if (player == NEXT_PLAYER) {
        return 0;
    }
    else {
        cout << "INVALID OPERATION SET_FLEET: PLAYER \"" << NEXT_PLAYER << "\" EXPECTED";
        return 1;
    }
}

void invalid(char* command, char NEXT_PLAYER) {
    cout << "INVALID OPERATION \"" << command << " \": THE OTHER PLAYER EXPECTED";
}

void SHOOT(char (*board)[BOARDx], char *NEXT_PLAYER, int *intactParts, char *secondCommand, int *place_A, int *place_B, int boardX,int boardY) {
    int x, y;
    char error[AMOUNT];
    cin >> y >> x;

    if (*NEXT_PLAYER == 'A') {
        if (0 <= x && x <= boardX && 0 <= y && y <= boardY && *place_A == 0 && *place_B == 0) {
            if (board[y][x] == '+') {
                board[y][x] = 'x';
                *intactParts -= 1;
            }
            else {
                return;
            }
        }
        else if(*place_A != 0 || *place_B != 0){
            cin >> error;
            if (strcmp(error, "[playerA]") == 0) {
                cout << "INVALID OPERATION \""<< secondCommand << " " << y << " " << x << "\": NOT ALL SHIPS PLACED" << endl;
                exit(0);
            }
            exit(0);
        }
        else {
            cin >> error;
            if (strcmp(error, "[playerA]") == 0) {
                cout << "INVALID OPERATION \"" << secondCommand << " " << y << " " << x << "\": FIELD DOES NOT EXIST" << endl;
                exit(0);
            }
            exit(0);
        }
    }
    else if (*NEXT_PLAYER == 'B'){
        if (0 <= x && x <= boardX && 0 <= y && y <= boardY && *place_A == 0 && *place_B == 0) {
            if (board[y][x] == '+') {
                board[y][x] = 'x';
                *intactParts -= 1;
            }
            else {
                return;
            }
        }
        else if (*place_A != 0 || *place_B != 0) {
            cin >> error;
            if (strcmp(error, "[playerB]") == 0) {
                cout << "INVALID OPERATION \"" << secondCommand << " " << y << " " << x << "\": NOT ALL SHIPS PLACED" << endl;
                exit(0);
            }
            exit(0);
        }
        else {
            cin >> error;
            if (strcmp(error, "[playerB]") == 0) {
                cout << "INVALID OPERATION \"" << secondCommand << " " << y << " " << x << "\": FIELD DOES NOT EXIST" << endl;
                exit(0);
            }
            exit(0);
        }
    }
}

void PRINT(int x, char(*board)[BOARDx], int* ALL_A, int* ALL_B, int boardX,int boardY) {
    if (x == 0) {
        for (int i = 0, j = 0; i <= BOARDx; i++) {

            if (i == boardX && j != boardY) {
                cout << endl;
                i = 0;
                j++;
            }
            else if (j == boardX && i == boardY) {
                break;
            }


            if (board[j][i] == '+') {
                cout << "+";
            }
            else if (board[j][i] == 'x') {
                cout << "x";
            }
            else if (board[j][i] == '#') {
                cout << "#";
            }
            else {
                cout << " ";
            }

        }
        cout << endl;
        cout << "PARTS REMAINING:: A : " << *ALL_A << " B : " << *ALL_B << endl;
    }
}

void secondCommandPRINT(char* secondCommand, char (*board)[BOARDx], int *intact_A, int *intact_B,int boardX ,int boardY) {
    cin >> secondCommand;
    if ((strcmp(secondCommand, "PRINT") == 0)) {
        int x;
        cin >> x;
        cin >> secondCommand;
        if ((strcmp(secondCommand, "[state]") == 0)) {
            PRINT(x, board, intact_A, intact_B, boardX, boardY);
        }
        else {
            cout << "INVALID OPERATION " << secondCommand << ": [state] EXPECTED" << endl;
            exit(0);
        }
    }
}


void checkSET_FLEET( int *CAR_value, int *BAT_value, int *CRU_value, int *DES_value, int *AllShips) {
    char player;

    cin >> player;

    if (checkInput(player) == 0) {

            cin >> *CAR_value >> *BAT_value >> *CRU_value >> *DES_value;
            *AllShips = *CAR_value + *BAT_value + *CRU_value + *DES_value;

    }
}

void placeREEF(char *command, char (*board)[BOARDx], int boardX, int boardY) {
    int y, x;
    cin >> y >> x;

    if (0 <= x && x <= boardX && 0 <= y && y <= boardY && y != (BOARDy/2)) {
        board[y][x] = '#';
    }
    else {
        cout << "INVALID OPERATION \"" << command << " " << y << " " << x << " " << "\": REEF IS NOT PLACED ON BOARD";
        exit(0);
    }
}