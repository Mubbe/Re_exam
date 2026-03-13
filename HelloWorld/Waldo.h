#ifndef WALDO_H
#define WALDO_H

#include "Play.h"
using namespace Play;


const int MAX_SIZE = 1000;


extern char board[MAX_SIZE][MAX_SIZE];
extern int gridSize;
extern int cellSize;
extern int score;
extern int waldoRow;
extern int waldoCol;
extern bool gameOver;
extern float timer;


void initboard();
void drawboard();
void checkClick();
void updateTimer(float elapsed);
void drawUI();
void gameOverScreen();

#endif
