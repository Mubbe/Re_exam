#define PLAY_IMPLEMENTATION
#define PLAY_USING_GAMEOBJECT_MANAGER
#include "Waldo.h"
#include <ctime>

using namespace Play;

int DISPLAY_WIDTH = 800;
int DISPLAY_HEIGHT = 600;
int DISPLAY_SCALE = 1;


void MainGameEntry(PLAY_IGNORE_COMMAND_LINE)
{
	srand(time(0));
	CreateManager(DISPLAY_WIDTH, DISPLAY_HEIGHT, DISPLAY_SCALE);
	initboard();
}


bool MainGameUpdate(float elapsedTime)
{
	ClearDrawingBuffer(cBlack);

	if (!gameOver)
	{
		updateTimer(elapsedTime);
		checkClick();
		drawboard();
		drawUI();
	}
	else
	{
		gameOverScreen();
	}

	PresentDrawingBuffer();

	return KeyDown(KEY_ESCAPE);
}

// Called once when quitting
int MainGameExit(void)
{
	DestroyManager();
	return PLAY_OK;
}
