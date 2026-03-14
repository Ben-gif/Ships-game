#ifndef STRUCTS_H

#define BOARDx 10
#define BOARDy 21
#define CARsize 5
#define BATsize 4
#define CRUsize 3
#define DESsize 2

struct BOARD {
    char board[BOARDy][BOARDx] = {};
} OCEAN;

struct PLAYERS {
    int maxShips;
    int numberOfShips;
    struct SHIPS {
        int intactParts;
        int allowedQuantity;
        int spicifiedShipQuantity;
        int placed;
        int shipLength;
        struct NUMBER {
            int value;
            int y;
            int x;

        } number[4];
    } CARRIER, BATTLESHIP, CRUISER, DESTROYER;
} A, B;

struct VALUES {
    int value;
}
A_CAR, B_CAR, A_BAT, B_BAT, A_CRU, B_CRU, A_DES, B_DES,
CAR_size, BAT_size, CRU_size, DES_size,
ALL_INTACT_A, ALL_INTACT_B;

void definition();

#endif // !STRUCTS_H
