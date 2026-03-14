#ifndef FUNCTIONS_H

#define BOARDx 10
#define BOARDy 21


#define CHARamount 100

char checkState(char* state);
char checkCommand(char* command);
char checkInput(char player);
void invalid(char* command, char NEXT_PLAYER);
int placedShips(int allowedNumber, int length, int* intactParts, int* allIntactParts, int* placed, int* number, int i);
void checkSET_FLEET(char* command, int* CAR_value, int* BAT_value, int* CRU_value, int* DES_value, int* AllShips);
void secondCommandPRINT(char* secondCommand, char(*board)[BOARDx], int* intact_A, int* intact_B, int boardX, int boardY);
void PRINT(int x, char(*board)[BOARDx], int* ALL_A, int* ALL_B);
void SHOOT(char(*board)[BOARDx], char* NEXT_PLAYER, int* intactParts, char* secondCommand, int* place_A, int* place_B, int boardX, int boardY);
void N_direction(int limit, int z, int y, int x, char(*board)[BOARDx], bool requirement, char* command, char direction, int i, char* shipClass, int boardX);
void S_direction(int limit, int z, int y, int x, char(*board)[BOARDx], bool requirement, char* command, char direction, int i, char* shipClass, int boardX);
void E_direction(int limit, int z, int y, int x, char(*board)[BOARDx], bool requirement, char* command, char direction, int i, char* shipClass, int boardX);
void W_direction(int limit, int z, int y, int x, char(*board)[BOARDx], bool requirement, char* command, char direction, int i, char* shipClass, int boardX);


#endif // !FUNCTIONS_H
