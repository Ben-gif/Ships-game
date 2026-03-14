#include <iostream>
using namespace std;

#define BOARDx 10
#define BOARDy 21
#define CARsize 5
#define BATsize 4
#define CRUsize 3
#define DESsize 2

#define AMOUNT 100

struct BOARD {
    char board[BOARDy][BOARDx] = {};
} OCEAN;

struct PLAYERS {
    int maxShips = 10;
    int numberOfShips{};
    struct SHIPS {
        int intactParts = 0;                        
        int allowedQuantity{};
        int placed = 0;
        int spicifiedShipQuantity{};
        int shipLength{};
        struct NUMBER {
            int value = -1;
            int y{};
            int x{};
            int direction{};
            int hull[5]{};
        } number[4]{};
    } CARRIER, BATTLESHIP, CRUISER, DESTROYER;
} A, B;

struct VALUES {
    int value{};
    char valueC = 'A';
}                                                         
A_CAR, B_CAR, A_BAT, B_BAT, A_CRU, B_CRU, A_DES, B_DES, 
CAR_size, BAT_size, CRU_size, DES_size,
ALL_INTACT_A, ALL_INTACT_B, WICH_PLAYER, 
TEMPORARY_DATA, INITIAL_A_x, INITIAL_A_y, INITIAL_B_x, INITIAL_B_y,
ADITIONAL_A_x, ADITIONAL_A_y, ADITIONAL_B_x, ADITIONAL_B_y;

void definition()
{

    A_CAR.value = 1, B_CAR.value = 1;
    A_BAT.value = 2, B_BAT.value = 2;
    A_CRU.value = 3, B_CRU.value = 3;
    A_DES.value = 4, B_DES.value = 4;

    CAR_size.value = CARsize;
    BAT_size.value = BATsize;
    CRU_size.value = CRUsize;
    DES_size.value = DESsize;

    A.CARRIER.shipLength = B.CARRIER.shipLength = CAR_size.value;
    A.BATTLESHIP.shipLength = B.BATTLESHIP.shipLength = BAT_size.value;
    A.CRUISER.shipLength = B.CRUISER.shipLength = CRU_size.value;
    A.DESTROYER.shipLength = B.DESTROYER.shipLength = DES_size.value;

    ALL_INTACT_A.value = A.CARRIER.intactParts + A.BATTLESHIP.intactParts + A.CRUISER.intactParts + A.DESTROYER.intactParts;
    ALL_INTACT_B.value = B.CARRIER.intactParts + B.BATTLESHIP.intactParts + B.CRUISER.intactParts + A.DESTROYER.intactParts;
    
    A.CARRIER.spicifiedShipQuantity = A_CAR.value;
    A.BATTLESHIP.spicifiedShipQuantity = A_BAT.value;
    A.CRUISER.spicifiedShipQuantity = A_CRU.value;
    A.DESTROYER.spicifiedShipQuantity = A_DES.value;

    B.CARRIER.spicifiedShipQuantity = B_CAR.value;
    B.BATTLESHIP.spicifiedShipQuantity = B_BAT.value;
    B.CRUISER.spicifiedShipQuantity = B_CRU.value;
    B.DESTROYER.spicifiedShipQuantity = B_DES.value;
}