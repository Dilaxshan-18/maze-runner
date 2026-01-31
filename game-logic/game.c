#include <stdio.h>
#include <stdlib.h>
#include "game.h"

// Globals
Wall walls[MAX_WALLS];
int wallCount = 0;
Stair stairs[MAX_STAIRS];
int stairCount = 0;
Pole poles[MAX_POLES];
int poleCount = 0;

// Dice
int rollMovementDice() {
    return rand() % 6 + 1;
}

char rollDirectionDice() {
    int r = rand() % 6 + 1;
    switch(r) {
        case 2: return 'N';
        case 3: return 'E';
        case 4: return 'S';
        case 5: return 'W';
        default: return ' ';
    }
}

// Check wall blocking movement
int isBlocked(int floor, int x1, int y1, int x2, int y2) {
    for(int i=0;i<wallCount;i++) {
        Wall w = walls[i];
        if(w.floor != floor) continue;

        // horizontal wall
        if(y1==y2 && y1==w.y1 && y2==w.y2 &&
           ((x1>=w.x1 && x1<=w.x2) || (x2>=w.x1 && x2<=w.x2)))
            return 1;

        // vertical wall
        if(x1==x2 && x1==w.x1 && x2==w.x2 &&
           ((y1>=w.y1 && y1<=w.y2) || (y2>=w.y1 && y2<=w.y2)))
            return 1;
    }
    return 0;
}

// Apply stairs or poles if landed
void checkStairsPoles(Player *p) {
    // stairs
    for(int i=0;i<stairCount;i++) {
        Stair s = stairs[i];
        if(p->floor==s.sf && p->x==s.sx && p->y==s.sy) {
            printf("%c lands on [%d,%d,%d] which is a stair cell.\n",
                   p->name, p->floor,p->x,p->y);
            p->floor = s.ef; p->x = s.ex; p->y = s.ey;
            printf("%c takes the stairs and now placed at [%d,%d,%d] in floor %d.\n",
                   p->name, p->floor,p->x,p->y,p->floor);
        }
        else if(p->floor==s.ef && p->x==s.ex && p->y==s.ey) {
            printf("%c lands on [%d,%d,%d] which is a stair cell.\n",
                   p->name, p->floor,p->x,p->y);
            p->floor = s.sf; p->x = s.sx; p->y = s.sy;
            printf("%c takes the stairs and now placed at [%d,%d,%d] in floor %d.\n",
                   p->name, p->floor,p->x,p->y,p->floor);
        }
    }
    // poles
    for(int i=0;i<poleCount;i++) {
        Pole pl = poles[i];
        if(p->floor==pl.sf && p->x==pl.x && p->y==pl.y) {
            printf("%c lands on [%d,%d,%d] which is a pole cell.\n",
                   p->name, p->floor,p->x,p->y);
            p->floor = pl.ef;
            printf("%c slides down and now placed at [%d,%d,%d] in floor %d.\n",
                   p->name, p->floor,p->x,p->y,p->floor);
        }
    }
}

int validCell(int floor, int x, int y) {
    if(floor == 0) {
        // Floor 1
        return (x >= 0 && x < WIDTH && y >= 0 && y < LENGTH);
    }
    if(floor == 1) {
        // Floor 2
        if(x >= 0 && x < WIDTH && y >= 0 && y < 8) return 1;
        if(x >= 0 && x < WIDTH && y >= 17 && y < LENGTH) return 1;
        if(x >= 6 && x < 10 && y >= 8 && y < 17) return 1;
        return 0;
    }
    if(floor == 2) {
        return (x >= 0 && x < WIDTH && y >= 8 && y < 17);
    }
    return 0;
}

// Move player
void movePlayer(Player *p, int steps, Flag flag, int *gameOver) {
    int dx=0,dy=0;
    if(p->direction=='N') dx=-1;
    if(p->direction=='S') dx=1;
    if(p->direction=='E') dy=1;
    if(p->direction=='W') dy=-1;

    int newX = p->x + dx*steps;
    int newY = p->y + dy*steps;

    // check boundaries or walls
    if(newX<0||newX>=WIDTH||newY<0||newY>=LENGTH ||
       isBlocked(p->floor,p->x,p->y,newX,newY)) {
        printf("%c rolls %d on the movement dice and cannot move in the %c direction. Player remains at [%d,%d,%d].\n",
               p->name, steps, p->direction,p->floor,p->x,p->y);

        checkStairsPoles(p);

        if(p->floor==flag.floor && p->x==flag.x && p->y==flag.y) {
            printf(" %c captures the flag at [%d,%d,%d]! Game Over.\n",
                   p->name,flag.floor,flag.x,flag.y);
            *gameOver=1;
        }
        return;
    }

    if(!validCell(p->floor, newX, newY)) {
        printf("%c tried to move into empty space! Stays at [%d,%d,%d]\n",
               p->name, p->floor, p->x, p->y);
        return;
    }

    // update position
    p->x=newX; p->y=newY;
    printf("%c rolls %d on the movement dice and moves %c by %d cells and is now at [%d,%d,%d].\n",
           p->name, steps, p->direction, steps, p->floor, p->x, p->y);

    // check stairs/poles
    checkStairsPoles(p);

    // check flag
    if(p->floor==flag.floor && p->x==flag.x && p->y==flag.y) {
        printf("%c captures the flag at [%d,%d,%d]! Game Over.\n",
               p->name,flag.floor,flag.x,flag.y);
        *gameOver=1;
    }
}

void printFloorLayout(int floor, Flag flag, Player players[], int numPlayers) {
    printf("\n--- Floor %d Layout ---\n", floor);

    for (int x = 0; x < WIDTH; x++) {
        for (int y = 0; y < LENGTH; y++) {

            // Check if flag is here
            if (flag.floor == floor && flag.x == x && flag.y == y) {
                printf("F ");
                continue;
            }

            // Check if a player is here
            int isPlayerHere = 0;
            for (int p = 0; p < numPlayers; p++) {
                if (players[p].floor == floor && players[p].x == x && players[p].y == y) {
                    printf("%c ", players[p].name);
                    isPlayerHere = 1;
                    break;
                }
            }
            if (isPlayerHere) continue;

            // Check for wall
            int isWall = 0;
            for (int w = 0; w < wallCount; w++) {
                if (walls[w].floor == floor &&
                    x >= walls[w].x1 && x <= walls[w].x2 &&
                    y >= walls[w].y1 && y <= walls[w].y2) {
                    printf("W ");
                    isWall = 1;
                    break;
                }
            }
            if (isWall) continue;

            // Check for stairs
            int isStair = 0;
            for (int s = 0; s < stairCount; s++) {
                if (stairs[s].sf == floor && stairs[s].sx == x && stairs[s].sy == y) {
                    printf("S ");
                    isStair = 1;
                    break;
                }
                if (stairs[s].ef == floor && stairs[s].ex == x && stairs[s].ey == y) {
                    printf("s ");
                    isStair = 1;
                    break;
                }
            }
            if (isStair) continue;

            // Check for poles
            int isPole = 0;
            for (int p = 0; p < poleCount; p++) {
                if ((poles[p].sf == floor && poles[p].x == x && poles[p].y == y) ||
                    (poles[p].ef == floor && poles[p].x == x && poles[p].y == y)) {
                    printf("P ");
                    isPole = 1;
                    break;
                }
            }
            if (isPole) continue;

            // Otherwise, print valid/empty
            if (validCell(floor, x, y))
                printf(". ");
            else
                printf("  ");
        }
        printf("\n");
    }
}
