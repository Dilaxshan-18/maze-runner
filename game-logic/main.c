#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "game.h"

int main() {
    // ---- read seed ----
    FILE *s=fopen("seed.txt","r");
    int seed;
    if(s){ fscanf(s,"%d",&seed); fclose(s); srand(seed);}
    else srand(time(NULL));

    // ---- read flag ----
    Flag flag;
    FILE *f=fopen("flag.txt","r");
    if(f){ fscanf(f,"%d %d %d",&flag.floor,&flag.x,&flag.y); fclose(f);}
    else { printf("Missing flag.txt\n"); return 1;}

    printf("DEBUG: Flag loaded at [%d,%d,%d]\n", flag.floor, flag.x, flag.y);

    // ---- read walls ----
    FILE *w=fopen("walls.txt","r");
    while(w && fscanf(w,"%d %d %d %d %d",&walls[wallCount].floor,
           &walls[wallCount].x1,&walls[wallCount].y1,
           &walls[wallCount].x2,&walls[wallCount].y2)==5){
        wallCount++;
    }
    if(w) fclose(w);

    // ---- read stairs ----
    FILE *st=fopen("stairs.txt","r");
    while(st && fscanf(st,"%d %d %d %d %d %d",&stairs[stairCount].sf,
           &stairs[stairCount].sx,&stairs[stairCount].sy,
           &stairs[stairCount].ef,&stairs[stairCount].ex,&stairs[stairCount].ey)==6){
        stairCount++;
    }
    if(st) fclose(st);

    // ---- read poles ----
    FILE *pl=fopen("poles.txt","r");
    while(pl && fscanf(pl,"%d %d %d %d",&poles[poleCount].sf,&poles[poleCount].ef,
           &poles[poleCount].x,&poles[poleCount].y)==4){
        poleCount++;
    }
    if(pl) fclose(pl);

    // ---- nit players ----
    Player players[3]={
        {'A',0,6,12,'N',0,0},
        {'B',0,9,8,'W',0,0},
        {'C',0,9,16,'E',0,0}
    };

    //---- print maze floor ----
    // for (int f = 0; f < FLOORS; f++) {
    //     printFloorLayout(f, flag, players, 3);
    // }

    int gameOver=0;
    while(!gameOver){
        for(int i=0;i<3 && !gameOver;i++){
            Player *p=&players[i];
            int mv=rollMovementDice();

            if(!p->inMaze){
                if(mv==6){
                    p->inMaze=1;
                    if(p->name=='A'){ p->x=5; p->y=12; }
                    if(p->name=='B'){ p->x=9; p->y=7; }
                    if(p->name=='C'){ p->x=9; p->y=17; }
                    printf("%c is at the starting area and rolls 6 on the movement dice and is placed on [%d,%d,%d] of the maze.\n",
                           p->name,p->floor,p->x,p->y);

                    checkStairsPoles(p);

                    if(p->floor==flag.floor && p->x==flag.x && p->y==flag.y){
                        printf("%c captures the flag at [%d,%d,%d]! Game Over.\n",
                               p->name,flag.floor,flag.x,flag.y);
                        gameOver=1;
                    }
                } else {
                    printf("%c is at the starting area and rolls %d on the movement dice cannot enter the maze.\n",p->name,mv);
                }
                continue;
            }

            p->moves++;
            if(p->moves%4==0){
                char newDir=rollDirectionDice();
                if(newDir!=' '){
                    p->direction=newDir;
                    printf("%c rolls %d on the movement dice and %c on the direction dice, changes direction to %c and moves %d cells and is now at [%d,%d,%d].\n",
                           p->name,mv,newDir,p->direction,mv,p->floor,p->x,p->y);
                    movePlayer(p,mv,flag,&gameOver);
                    continue;
                }
            }

            movePlayer(p,mv,flag,&gameOver);
        }
    }
    return 0;
}
