#ifndef GAME_H
#define GAME_H

#define FLOORS 3
#define WIDTH 10
#define LENGTH 25
#define MAX_WALLS 100
#define MAX_STAIRS 50
#define MAX_POLES 50

typedef struct {
    char name;
    int floor, x, y;
    char direction; 
    int inMaze;
    int moves;
} Player;

typedef struct {
    int floor, x, y;
} Flag;

typedef struct {
    int floor, x1, y1, x2, y2;
} Wall;

typedef struct {
    int sf, sx, sy, ef, ex, ey;
} Stair;

typedef struct {
    int sf, ef, x, y;
} Pole;

// Globals
extern Wall walls[MAX_WALLS];
extern int wallCount;
extern Stair stairs[MAX_STAIRS];
extern int stairCount;
extern Pole poles[MAX_POLES];
extern int poleCount;

// Dice
int rollMovementDice();
char rollDirectionDice();

// Core Logic
int isBlocked(int floor, int x1, int y1, int x2, int y2);
void checkStairsPoles(Player *p);
int validCell(int floor, int x, int y);
void movePlayer(Player *p, int steps, Flag flag, int *gameOver);
void printFloorLayout(int floor, Flag flag, Player players[], int numPlayers);

#endif
