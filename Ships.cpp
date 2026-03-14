#include <iostream>
#include <stdlib.h>
#include "../Structs/prj.cpp"
#include "../Functions/Functions.cpp"

using namespace std;

#define CHARamount 100
#define STARTpoint 0

void checkWhile(char* command, int *placeShipsTimes_A, int *placeShipsTimes_B);
int checkClass(char* shipClass, char* NEXT_PLAYER, int i, int x, int y, char direction, char* command);
void PLAYER_ACTION(char* command, const char* player, int* Amount, int* SecondAmount, char* NEXT_PLAYER, char (*board)[BOARDx], int* Intact, int boardX, int boardY, int* A_intact, int* B_intact);
void playerPLACE_SHIP(char* command, char* NEXT_PLAYER, char(*board)[BOARDx], int boardX, int boardY);
void STATE(char* state, char* command);
void N_direction(int limit, int z, int y, int x, char(*board)[BOARDx], bool requirement, char* command, char direction, int i, char* shipClass, int boardX, int(*HULL)[5], int* ALL, int INITx);
void S_direction(int limit, int z, int y, int x, char(*board)[BOARDx], bool requirement, char* command, char direction, int i, char* shipClass, int boardX, int(*HULL)[5], int* ALL, int INITx);
void E_direction(int limit, int z, int y, int x, char(*board)[BOARDx], bool requirement, char* command, char direction, int i, char* shipClass, int boardX, int(*HULL)[5], int* ALL, int INITx);
void W_direction(int limit, int z, int y, int x, char(*board)[BOARDx], bool requirement, char* command, char direction, int i, char* shipClass, int boardX, int(*HULL)[5], int* ALL, int INITx);
void loadGame(char* command);
int placedShips(int allowedNumber, int length, int* allIntactParts, int* placed, PLAYERS::SHIPS::NUMBER* SpecificShip, int i, int x, int y, char direction, char* shipClass, char* command);

int main()
{
    char command[CHARamount], state[CHARamount];
    int firstState = 1;
    INITIAL_A_x.value = INITIAL_B_x.value = BOARDx;
    INITIAL_A_y.value = INITIAL_B_y.value = BOARDy;

    ADITIONAL_A_x.value = ADITIONAL_B_x.value = STARTpoint;
    ADITIONAL_A_y.value = STARTpoint;

    definition();

    cin >> command;

    if (strcmp(command, "[state]") == 0) {
        STATE(command, state);
        firstState = 0;
    }
    else {
        A.numberOfShips = A_CAR.value + A_BAT.value + A_CRU.value + A_DES.value;
        B.numberOfShips = B_CAR.value + B_BAT.value + B_CRU.value + B_DES.value;
    };

    int shipsToBePlaced_A = A.numberOfShips, shipsToBePlaced_B = B.numberOfShips; //number of times PLACE_SHIP command will have to occur

    while (cin.good()) {

        if (firstState == 0) {
            cin >> command;
        } else if(firstState != 0){
            firstState = 0;
        }
        
        checkWhile(command, &(shipsToBePlaced_A), &(shipsToBePlaced_B));

        if (shipsToBePlaced_A == 0 && shipsToBePlaced_B == 0) {
            if (ALL_INTACT_A.value == 0) {
                cout << "B won";
                exit(0);
            } else if (ALL_INTACT_B.value == 0){
                cout << "A won";
                exit(0);
            }
        }

    }
}


void checkWhile(char* command, int* placeShipsTimes_A, int* placeShipsTimes_B) {

    if (WICH_PLAYER.valueC == 'A') {
        PLAYER_ACTION(command, "[playerA]", placeShipsTimes_A, placeShipsTimes_B, &(WICH_PLAYER.valueC), OCEAN.board, &(ALL_INTACT_B.value), INITIAL_A_x.value, INITIAL_A_y.value, &(ALL_INTACT_A.value), &(ALL_INTACT_B.value));
    }
    else if (WICH_PLAYER.valueC == 'B') {
        PLAYER_ACTION(command, "[playerB]", placeShipsTimes_B, placeShipsTimes_A, &(WICH_PLAYER.valueC), OCEAN.board, &(ALL_INTACT_A.value), INITIAL_B_x.value, INITIAL_B_y.value, &(ALL_INTACT_A.value), &(ALL_INTACT_B.value));
    }
}

void STATE(char *state, char *command) {

    while (strcmp(command, "[state]") != 0) {
        cin >> command;

        if (strcmp(command, "SET_FLEET") == 0) {
            checkSET_FLEET(&(A_CAR.value), &(A_BAT.value), &(A_CRU.value), &(A_DES.value), &(A.numberOfShips));

            cin >> command;

            checkSET_FLEET(&(B_CAR.value), &(B_BAT.value), &(B_CRU.value), &(B_DES.value), &(B.numberOfShips));

        }
        else if (strcmp(command, "SHIP") == 0) {
            loadGame(command);
        }
        else if (strcmp(command, "NEXT_PLAYER") == 0) {
            cin >> WICH_PLAYER.valueC;
        }
        else if (strcmp(command, "INIT_POSITION") == 0) {
            char player;
            cin >> player;
            if (player == 'A') {
                cin >> ADITIONAL_A_y.value >> ADITIONAL_A_x.value >> INITIAL_A_y.value >> INITIAL_A_x.value;
            } else if (player == 'B') {
                cin >> ADITIONAL_B_y.value >> ADITIONAL_B_x.value >> INITIAL_B_y.value >> INITIAL_B_x.value;
            }
        }
        else if (strcmp(command, "REEF") == 0) {
            placeREEF(command ,OCEAN.board, BOARDx, BOARDy);
        }
    }
}


void loadGame(char* command) {

    while (strcmp(command, "SHIP") == 0) {

            cin >> WICH_PLAYER.valueC;
            playerPLACE_SHIP(command, &(WICH_PLAYER.valueC), OCEAN.board, BOARDx, BOARDy);

        cin >> command;
    }

}

void PLAYER_ACTION(char* command, const char *player, int* Amount, int* SecondAmount, char* NEXT_PLAYER, char (*board)[BOARDx], int* Intact, int boardX, int boardY, int* A_intact, int* B_intact) {
    char secondCommand[CHARamount], error[CHARamount];
    int x, y, limitA=0, limitB=0;

    if ((strcmp(command, player) == 0)) {
        if (*Amount != 0) {
            while (*Amount != 0) {
                cin >> secondCommand;
                if ((strcmp(secondCommand, "SHOOT") == 0)) {
                    cin >> x >> y >> error;
                    if (strcmp(error, player) != 0) {
                        cout << "INVALID OPERATION \"" << secondCommand << " " << x << " " << y << "\": NOT ALL SHIPS ARE PLACED" << endl;
                    }
                    exit(0);
                }
                else if ((strcmp(secondCommand, "PLACE_SHIP") == 0)) {
                    (*Amount)--;
                    playerPLACE_SHIP(secondCommand, NEXT_PLAYER, board, boardX, boardY);
                }
                else if (strcmp(secondCommand, player) == 0 && *Amount != 0) {
                    if (strcmp(player, "[playerA]") == 0) {
                        *NEXT_PLAYER = 'B';
                    } else if (strcmp(player, "[playerB]") == 0){
                        *NEXT_PLAYER = 'A';
                    }
                    return;
                }
                else if (strcmp(command, player) != 0 && *SecondAmount != 0) {
                    cout << "INVALID OPERATION \"" << secondCommand << "\": PLACE_SHIP EXPECTED";
                    exit(0);
                }
            }
            cin >> secondCommand;
            if (strcmp(secondCommand, player) != 0) {
                cout << "INVALID OPERATION \"" << secondCommand << "\": [state] EXPECTED";
            }
            if (strcmp(player, "[playerA]") == 0) {
                *NEXT_PLAYER = 'B';
            }
            else if (strcmp(player, "[playerB]") == 0) {
                *NEXT_PLAYER = 'A';
            }
        }
        else {
            cin >> secondCommand;
            if ((strcmp(secondCommand, "SHOOT") == 0)) {
                SHOOT(board, NEXT_PLAYER, Intact, secondCommand, SecondAmount, Amount, BOARDx, BOARDy);
            }
            cin >> command;
            if (strcmp(command, player) != 0 && Amount == 0) {
                cout << "INVALID OPERATION \"" << command << "\": "<< player << " EXPECTED";
                exit(0);
            }
            
            if (strcmp(player, "[playerA]") == 0) {
                *NEXT_PLAYER = 'B';
            }
            else if (strcmp(player, "[playerB]") == 0) {
                *NEXT_PLAYER = 'A';
            }
        }
    }
    else if ((strcmp(command, "[state]") == 0)) {
        secondCommandPRINT(secondCommand, board, A_intact, B_intact, BOARDx, BOARDy);
    }
    else if (strcmp(command, "") != 0) {
        invalid(command, *NEXT_PLAYER);
        exit(0);
    }
}


void playerPLACE_SHIP(char* command, char *NEXT_PLAYER, char (*board)[BOARDx], int boardX, int boardY) {
    char direction, shipClass[4];
    int x, y, i;
    int z = 0, j = 0;
    bool requirement = false;
    int limitYb = (BOARDy - 1) / 2;
    int limitYa = (BOARDy - 1) / 2;
    int limitA, limitB;
    int HULL_A, HULL_B;

    if (boardY != BOARDy) {
        limitYb = ADITIONAL_B_y.value;
        limitYa = boardX;
    }

        cin >> y >> x >> direction >> i >> shipClass;

    if (*NEXT_PLAYER == 'A') {
        HULL_A = checkClass(shipClass, NEXT_PLAYER, i, x, y, direction, command);
        limitA = HULL_A-1;

        int(*parameter)[5] = 0;

        if (strcmp(shipClass, "CAR") == 0) {
            parameter = &(A.CARRIER.number[i].hull);
        }
        else if (strcmp(shipClass, "BAT") == 0) {
            parameter = &(A.BATTLESHIP.number[i].hull);
        }
        else if (strcmp(shipClass, "CRU") == 0) {
            parameter = &(A.CRUISER.number[i].hull);
        }
        else if (strcmp(shipClass, "DES") == 0) {
            parameter = &(A.DESTROYER.number[i].hull);
        }

        if (direction == 'S') {
            if (ADITIONAL_A_y.value <= (y - limitA) && (y - limitA) <= limitYa) {
                requirement = true;
            }
            S_direction(limitA, z, y, x, board, requirement, command, direction, i, shipClass, boardX, parameter, &(ALL_INTACT_A.value), ADITIONAL_A_x.value);
        }

        else if (direction == 'E') {
            if (ADITIONAL_A_y.value <= y && y <= limitYa) {
                requirement = true;
            }
            E_direction(limitA, z, y, x, board, requirement, command, direction, i, shipClass, boardX, parameter, &(ALL_INTACT_A.value), ADITIONAL_A_x.value);
        }

        else if (direction == 'W') {
            if (ADITIONAL_A_y.value <= y && y <= limitYa) {
                requirement = true;
            }
            W_direction(limitA, z, y, x, board, requirement, command, direction, i, shipClass, boardX, parameter, &(ALL_INTACT_A.value), ADITIONAL_A_x.value);
        }
        else if (direction == 'N') {
            if (ADITIONAL_A_y.value <= (y + limitA) && (y + limitA) <= limitYa) {
                requirement = true;
            }
            N_direction(limitA, z, y, x, board, requirement, command, direction, i, shipClass, boardX, parameter, &(ALL_INTACT_A.value), ADITIONAL_A_x.value);
        }
    }

    else if (*NEXT_PLAYER == 'B') {
        HULL_B = checkClass(shipClass, NEXT_PLAYER, i, x ,y, direction, command);
        limitB = HULL_B-1;

        int(*parameter)[5] = 0;

        if (strcmp(shipClass, "CAR") == 0) {
            parameter = &(B.CARRIER.number[i].hull);
        }
        else if (strcmp(shipClass, "BAT") == 0) {
            parameter = &(B.BATTLESHIP.number[i].hull);
        }
        else if (strcmp(shipClass, "CRU") == 0) {
            parameter = &(B.CRUISER.number[i].hull);
        }
        else if (strcmp(shipClass, "DES") == 0) {
            parameter = &(B.DESTROYER.number[i].hull);
        }

        if (direction == 'S') {
            if (boardY >= (y - limitB) && (y - limitB) >= limitYb) {
                requirement = true;
            }
            S_direction(limitB, z, y, x, board, requirement, command, direction, i, shipClass, boardX, parameter, &(ALL_INTACT_B.value), ADITIONAL_B_x.value);
        }

        else if (direction == 'E') {
            if (boardY >= y && y >= limitYb) {
                requirement = true;
            }
            E_direction(limitB, z, y, x, board, requirement, command, direction, i, shipClass, boardX, parameter, &(ALL_INTACT_B.value), ADITIONAL_B_x.value);
        }

        else if (direction == 'W') {
            if (boardY >= y && y >= limitYb) {
                requirement = true;
            }
            W_direction(limitB, z, y, x, board, requirement, command, direction, i, shipClass, boardX, parameter, &(ALL_INTACT_B.value), ADITIONAL_B_x.value);
        }

        else if (direction == 'N') {
            if (boardY >= (y + limitB) && (y + limitB) >= limitYb) {
                requirement = true;
            }
            N_direction(limitB, z, y, x, board, requirement, command, direction, i, shipClass, boardX, parameter, &(ALL_INTACT_B.value), ADITIONAL_B_x.value);
        }
    }
}

int checkClass(char* shipClass, char* NEXT_PLAYER, int i,int x,int y,char direction, char*command) {
    if (*NEXT_PLAYER == 'A') {
        if (strcmp(shipClass, "CAR") == 0) {
            return placedShips(A_CAR.value, CAR_size.value, &(ALL_INTACT_A.value), &(A.CARRIER.placed), &(A.CARRIER.number[i]), i, x , y, direction, shipClass, command);
        }
        else if (strcmp(shipClass, "BAT") == 0) {
            return placedShips(A_BAT.value, BAT_size.value, &(ALL_INTACT_A.value), &(A.BATTLESHIP.placed), &(A.BATTLESHIP.number[i]), i, x, y, direction, shipClass, command);
        }
        else if (strcmp(shipClass, "CRU") == 0) {
            return placedShips(A_CRU.value, CRU_size.value, &(ALL_INTACT_A.value), &(A.CRUISER.placed), &(A.CRUISER.number[i]), i, x, y, direction, shipClass, command);
        }
        else if (strcmp(shipClass, "DES") == 0) {
            return placedShips(A_DES.value, DES_size.value, &(ALL_INTACT_A.value), &(A.DESTROYER.placed), &(A.DESTROYER.number[i]), i, x, y, direction, shipClass, command);
        }
    }
    else if (*NEXT_PLAYER == 'B') {
        if (strcmp(shipClass, "CAR") == 0) {
            return placedShips(B_CAR.value, CAR_size.value, &(ALL_INTACT_B.value), &(B.CARRIER.placed), &(B.CARRIER.number[i]), i, x, y, direction, shipClass, command);
        }
        else if (strcmp(shipClass, "BAT") == 0) {
            return placedShips(B_BAT.value, BAT_size.value, &(ALL_INTACT_B.value), &(B.BATTLESHIP.placed),  &(B.BATTLESHIP.number[i]), i, x, y, direction, shipClass, command);
        }
        else if (strcmp(shipClass, "CRU") == 0) {
            return placedShips(B_CRU.value, CRU_size.value, &(ALL_INTACT_B.value), &(B.CRUISER.placed), &(B.CRUISER.number[i]), i, x, y, direction, shipClass, command);
        }
        else if (strcmp(shipClass, "DES") == 0) {
            return placedShips(B_DES.value, DES_size.value, &(ALL_INTACT_B.value), &(B.DESTROYER.placed), &(B.DESTROYER.number[i]), i, x, y, direction, shipClass, command);
        }
    }
    exit(0);
}

int placedShips(int allowedNumber, int length, int* allIntactParts, int *placed, PLAYERS::SHIPS::NUMBER * SpecificShip, int i, int x, int y, char direction, char* shipClass, char* command) {
  

    if (strcmp(command, "SHIP") == 0) {
        cin >> TEMPORARY_DATA.value;
    }

    if (SpecificShip->value == -1 && i < allowedNumber && *placed < allowedNumber) {
        *placed += 1;
        SpecificShip->value = 0;
        SpecificShip->x = x;
        SpecificShip->y = y;
        SpecificShip->direction = direction;

        for (int j = length-1; j >= 0; j--) {
            SpecificShip->hull[j] = TEMPORARY_DATA.value % 10;
            TEMPORARY_DATA.value /= 10;
        }

        *allIntactParts += length;

        return length;
    }
    else if (SpecificShip->value != -1) {
        cout << "INVALID OPERATION \"" << command << " " << y << " " << x << " " << direction << " " << i << " " << shipClass << "\": SHIP ALREADY PRESENT";
        exit(0);
    }
    else if(*placed >= allowedNumber) {
        cout << "INVALID OPERATION \"" << command << " " << y << " " << x << " " << direction << " " << i << " " << shipClass << "\": ALL SHIPS OF THE CLASS ALREADY SET";
        exit(0);
    }

    exit(0);
}


void N_direction(int limit, int z, int y, int x, char(*board)[BOARDx], bool requirement, char* command, char direction, int i, char* shipClass, int boardX, int (*HULL)[5], int *ALL, int INITx) {


    while (limit >= z) {
        if (INITx <= x && x <= boardX && requirement == true) {
            if (board[y+z][x] == '+' /*|| board[y + z][x - 1] == '+' || board[y + z][x + 1] == '+' || board[y - 1][x] == '+' || board[y - 1][x + 1] == '+' || board[y - 1][x - 1] == '+' || board[y + limit][x] == '+' || board[y + limit][x + 1] == '+' || board[y + limit][x - 1] == '+'*/) {
                if (strcmp(command, "PLACE_SHIP") == 0) {
                    cout << "INVALID OPERATION \"" << command << " " << y << " " << x << " " << direction << " " << i << " " << shipClass << "\": PLACING SHIP TOO CLOSE TO OTHER SHIP";
                    exit(0);
                }
                else if (strcmp(command, "SHIP") == 0) {
                    cout << "INVALID OPERATION \"" << command << " " << WICH_PLAYER.valueC << " " << y << " " << x << " " << direction << " " << i << " " << shipClass << "\": PLACING SHIP TOO CLOSE TO OTHER SHIP";
                    exit(0);
                }
            }
            else if (board[y + z][x] == '#') {
                cout << "INVALID OPERATION \"" << command << " " << y << " " << x << " " << direction << " " << i << " " << shipClass << "\": PLACING SHIP ON REEF";
                exit(0);
            }
            else if (board[y + z][x] != '+' && board[y + z][x] != '#' && z == limit) {
                for (int size = 0; limit >= size; size++) {
                    if ((*HULL)[size] == 0 && strcmp(command , "SHIP") == 0) {
                        *ALL -= 1;
                        board[y + size][x] = 'x';
                    }
                    else if ((*HULL)[size] == 1 && strcmp(command, "SHIP") == 0) {
                        board[y + size][x] = '+';
                    }
                    else {
                        board[y + size][x] = '+';
                    }

                }
            }
            z++;
        }
        else {
            cout << "INVALID OPERATION \"" << command << " " << y << " " << x << " " << direction << " " << i << " " << shipClass << "\": NOT IN STARTING POSITION" << endl;
            exit(0);
        }
    }
}

void S_direction(int limit, int z, int y, int x, char(*board)[BOARDx], bool requirement, char* command, char direction, int i, char* shipClass, int boardX, int(*HULL)[5], int* ALL, int INITx) {
    
    while (limit >= z) {
        if (INITx <= x && x <= boardX && requirement == true) {
            if (board[y-z][x] == '+' /*|| board[y - z][x - 1] == '+' || board[y - z][x + 1] == '+' || board[y + 1][x] == '+' || board[y + 1][x + 1] == '+' || board[y + 1][x - 1] == '+' || board[y - limit][x] == '+' || board[y - limit][x + 1] == '+' || board[y - limit][x - 1] == '+'*/) {
                if (strcmp(command, "PLACE_SHIP") == 0) {
                    cout << "INVALID OPERATION \"" << command << " " << y << " " << x << " " << direction << " " << i << " " << shipClass << "\": PLACING SHIP TOO CLOSE TO OTHER SHIP";
                    exit(0);
                }
                else if (strcmp(command, "SHIP") == 0) {
                    cout << "INVALID OPERATION \"" << command << " " << WICH_PLAYER.valueC << " " << y << " " << x << " " << direction << " " << i << " " << shipClass << "\": PLACING SHIP TOO CLOSE TO OTHER SHIP";
                    exit(0);
                }
            }
            else if (board[y - z][x] == '#') {
                cout << "INVALID OPERATION \"" << command << " " << y << " " << x << " " << direction << " " << i << " " << shipClass << "\": PLACING SHIP ON REEF";
                exit(0);
            }
            else if (board[y - z][x] != '+' && board[y - z][x] != '#' && z == limit) {
                for (int size = 0; limit >= size; size++) {
                    if ((*HULL)[size] == 0 && strcmp(command, "SHIP") == 0) {
                        *ALL -= 1;
                        board[y - size][x] = 'x';
                    }
                    else if ((*HULL)[size] == 1 && strcmp(command, "SHIP") == 0) {
                        board[y - size][x] = '+';;
                    }
                    else {
                        board[y-size][x] = '+';
                    }

                }
            }
            z++;
        }
        else {
            cout << "INVALID OPERATION \"" << command << " " << y << " " << x << " " << direction << " " << i << " " << shipClass << "\": NOT IN STARTING POSITION" << endl;
            exit(0);
        }
    }
}

void E_direction(int limit, int z, int y, int x, char(*board)[BOARDx], bool requirement, char* command, char direction, int i, char* shipClass, int boardX, int(*HULL)[5], int* ALL, int INITx) {
    
    while (limit >= z) {
        if (INITx <= (x - limit) && (x - limit) <= boardX && requirement == true) {
            if (board[y][x-z] == '+' /*|| board[y + 1][x - z] == '+' || board[y - 1][x - z] == '+' || board[y][x + 1] == '+' || board[y + 1][x + 1] == '+' || board[y - 1][x + 1] == '+' || board[y][x - limit] == '+' || board[y + 1][x - limit] == '+' || board[y - 1][x - limit] == '+' */ ) {
                if (strcmp(command, "PLACE_SHIP") == 0) {
                    cout << "INVALID OPERATION \"" << command << " " << y << " " << x << " " << direction << " " << i << " " << shipClass << "\": PLACING SHIP TOO CLOSE TO OTHER SHIP";
                    exit(0);
                }
                else if (strcmp(command, "SHIP") == 0) {
                    cout << "INVALID OPERATION \"" << command << " " << WICH_PLAYER.valueC << " " << y << " " << x << " " << direction << " " << i << " " << shipClass << "\": PLACING SHIP TOO CLOSE TO OTHER SHIP";
                    exit(0);
                }
            }
            else if (board[y][x - z] == '#') {
                cout << "INVALID OPERATION \"" << command << " " << y << " " << x << " " << direction << " " << i << " " << shipClass << "\": PLACING SHIP ON REEF";
                exit(0);
            }
            else if (board[y][x - z] != '+' && board[y][x - z] != '#' && z == limit) {
                for (int size = 0; limit >= size; size++) {
                    if ((*HULL)[size] == 0 && strcmp(command, "SHIP") == 0) {
                        *ALL -= 1;
                        board[y][x - size] = 'x';
                    }
                    else if ((*HULL)[size] == 1 && strcmp(command, "SHIP") == 0) {
                        board[y][x - size] = '+';
                    }
                    else {
                        board[y][x-size] = '+';
                    }

                }
            }
            z++;
        }
        else {
            cout << "INVALID OPERATION \"" << command << " " << y << " " << x << " " << direction << " " << i << " " << shipClass << "\": NOT IN STARTING POSITION" << endl;
            exit(0);
        }
    }
}

void W_direction(int limit, int z, int y, int x, char(*board)[BOARDx], bool requirement, char* command, char direction, int i, char* shipClass, int boardX, int(*HULL)[5], int* ALL, int INITx) {
    
    while (limit >= z) {
        if (INITx <= (x + limit) && (x + limit) <= boardX && requirement == true) {
            if (board[y][x + z] == '+' /*|| board[y + 1][x + z] == '+' || board[y - 1][x + z] == '+' || board[y][x - 1] == '+' || board[y + 1][x - 1] == '+' || board[y - 1][x - 1] == '+' || board[y][x + limit] == '+' || board[y + 1][x + limit] == '+' || board[y - 1][x + limit] == '+'*/) {
                if (strcmp(command, "PLACE_SHIP") == 0) {
                    cout << "INVALID OPERATION \"" << command << " " << y << " " << x << " " << direction << " " << i << " " << shipClass << "\": PLACING SHIP TOO CLOSE TO OTHER SHIP";
                    exit(0);
                }
                else if (strcmp(command, "SHIP") == 0) {
                    cout << "INVALID OPERATION \"" << command << " " << WICH_PLAYER.valueC << " " << y << " " << x << " " << direction << " " << i << " " << shipClass << "\": PLACING SHIP TOO CLOSE TO OTHER SHIP";
                    exit(0);
                }
            }
            else if (board[y][x + z] == '#') {
                cout << "INVALID OPERATION \"" << command << " " << y << " " << x << " " << direction << " " << i << " " << shipClass << "\": PLACING SHIP ON REEF";
                exit(0);
            }
            else if (board[y][x + z] != '+' && board[y][x + z] != '#' && z == limit) {
                for (int size = 0; limit >= size; size++) {
                    if ((*HULL)[size] == 0 && strcmp(command, "SHIP") == 0) {
                        *ALL -= 1;
                        board[y][x + size] = 'x';
                    }
                    else if ((*HULL)[size] == 1 && strcmp(command, "SHIP") == 0) {
                        board[y][x + size] = '+';;
                    }
                    else {
                        board[y][x+size] = '+';
                    }

                }
            }
            z++;
        }
        else {
            cout << "INVALID OPERATION \"" << command << " " << y << " " << x << " " << direction << " " << i << " " << shipClass << "\": NOT IN STARTING POSITION" << endl;
            exit(0);
        }
    }
}