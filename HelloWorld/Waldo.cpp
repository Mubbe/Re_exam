#include "Waldo.h"
#include <cstdlib>
#include <ctime>
#include <string>

char board[MAX_SIZE][MAX_SIZE];
int gridSize = 3;
int cellSize = 50;
int score = 0;
int waldoRow;
int waldoCol;
bool gameOver = false;
float timer = 60.0f;
int WIDTH = 800;

void initboard()
{
	
	for (int r = 0; r < gridSize; r++)
	{
		for (int c = 0; c < gridSize; c++)
		{
			board[r][c] = 'X';
		}
	}

	
	waldoRow = rand() % gridSize/3;
	waldoCol = rand() % gridSize/3;

	board[waldoRow][waldoCol] = '+';
}

void drawboard()
{
	cellSize = WIDTH / gridSize;

	// Draw grid
	for (int r = 0; r <= gridSize; r++)
	{
		float y = r * cellSize;
		DrawLine(Point2D(0, y), Point2D(gridSize * cellSize, y), cWhite);
	}

	for (int c = 0; c <= gridSize; c++)
	{
		float x = c * cellSize;
		DrawLine(Point2D(x, 0), Point2D(x, gridSize * cellSize), cWhite);
	}

	// Draw symbols
	for (int r = 0; r < gridSize; r++)
	{
		for (int c = 0; c < gridSize; c++)
		{
			int x = c * cellSize + cellSize / 2 - 5;
			int y = r * cellSize + cellSize / 2 - 5;

			char text[2] = { board[r][c], '\0' };

			if (board[r][c] == '+')
				DrawDebugText(Point2D(x, y), text, cRed);
			else
				DrawDebugText(Point2D(x, y), text, cWhite);
		}
	}
}


void checkClick()
{
	if (GetMouseButton(LEFT))
	{
		Point2D mouse = GetMousePos();
		int col = mouse.x / cellSize;
		int row = mouse.y / cellSize;

		if (row == waldoRow && col == waldoCol)
		{
			score++;
			gridSize++;
			initboard();
		}
	}
}

void updateTimer(float elapsed)
{
	timer -= elapsed;
	if (timer <= 0) gameOver = true;
	
}

void drawUI()
{
	std::string scoreText = "Score: " + std::to_string(score);
	DrawDebugText(Point2D(10, gridSize * cellSize + 10), scoreText.c_str(), cWhite);

	std::string timeText = "Time: " + std::to_string((int)timer);
	DrawDebugText(Point2D(10, gridSize * cellSize + 30), timeText.c_str(), cWhite);
}

void gameOverScreen()
{
	DrawDebugText(Point2D(150, 150), "GAME OVER", cRed, true);

	std::string scoreText = "Score: " + std::to_string(score);
	DrawDebugText(Point2D(150, 200), scoreText.c_str(), cWhite, true);

	DrawDebugText(Point2D(150, 250), "Press R to Restart", cWhite, true);

	if (KeyPressed(KEY_R))
	{
		gridSize = 3;
		score = 0;
		timer = 60;
		gameOver = false;
		initboard();
	}
}
