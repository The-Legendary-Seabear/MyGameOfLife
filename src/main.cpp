/*
Raylib example file.
This is an example main file for a simple raylib project.
Use this as a starting point or replace it with your code.

by Jeffery Myers is marked with CC0 1.0. To view a copy of this license, visit https://creativecommons.org/publicdomain/zero/1.0/

*/

#include "raylib.h"

#include "resource_dir.h"	// utility header for SearchAndSetResourceDir
#include <vector>

const int screenWidth = 800;
const int screenHeight = 800;

const int gridWidth = 80;
const int gridHeight = 80;

const float cellWidth = screenWidth / (float)gridWidth;
const float cellHeight = screenHeight / (float)gridHeight;

using Cells = std::vector<bool>;

bool ReadCell(int x, int y, const Cells& cells) {
	if (x < 0) x = gridWidth - 1;
	else if (x > gridWidth - 1) x = 0;

	if (y < 0) y = gridHeight - 1;
	else if (y > gridHeight - 1) y = 0;

	return cells[x + (y * gridWidth)];
}

void WriteCell(int x, int y, bool value, Cells& cells) {
	if (x < 0) x = gridWidth - 1;
	else if (x > gridWidth - 1) x = 0;

	if (y < 0) y = gridHeight - 1;
	else if (y > gridHeight - 1) y = 0;

	cells[x + (y * gridWidth)] = value;
}

void RandomizeCells(Cells& cells) {
	for (int i = 0; i < cells.size(); i++) {
		cells[i] = GetRandomValue(0, 1);
	}
}

int CountLiveNeighbors(int x, int y, const Cells& cells) {
	int count = 0;

	if (ReadCell(x - 1, y - 1, cells)) count++;
	if (ReadCell(x, y - 1, cells)) count++;
	if (ReadCell(x + 1, y - 1, cells)) count++;

	if (ReadCell(x - 1, y, cells)) count++;
	if (ReadCell(x + 1, y, cells)) count++;

	if (ReadCell(x - 1, y + 1, cells)) count++;
	if (ReadCell(x, y + 1, cells)) count++;
	if (ReadCell(x + 1, y + 1, cells)) count++;


	return count;
}

int main ()
{
	// randomize seed value using the system clock
		//SetRandomSeed((unsigned int)time(NULL));

	// Tell the window to use vsync and work on high DPI displays
	SetConfigFlags(FLAG_VSYNC_HINT | FLAG_WINDOW_HIGHDPI);

	// Create the window and OpenGL context
	InitWindow(screenWidth, screenHeight, "Game of Life");

	// Utility function from resource_dir.h to find the resources folder and set it as the current working directory so we can load from it
	SearchAndSetResourceDir("resources");

	SetTargetFPS(5);

	Cells currentGeneration(gridWidth * gridHeight);
	Cells nextGeneration(gridWidth * gridHeight);

	RandomizeCells(currentGeneration);
	
	// game loop
	while (!WindowShouldClose())		// run the loop until the user presses ESCAPE or presses the Close button on the window
	{
		std::fill(nextGeneration.begin(), nextGeneration.end(), false);

		// randomize cells if spacebar is pressed
		if (GetKeyPressed() == KEY_SPACE) {
			// randomize current generation
			RandomizeCells(currentGeneration);
		}

		// drawing
		BeginDrawing();

		// Setup the back buffer for drawing (clear color and depth buffers)
		ClearBackground(BLACK);

		for (int y = 0; y < gridHeight; y++) {
			for (int x = 0; x < gridWidth; x++) {
				int count = CountLiveNeighbors(x, y, currentGeneration);
				bool isAlive = ReadCell(x, y, currentGeneration);
				int index = x + (y * gridWidth);
				// Conway's Game of Life rules:
					// 1. Live cell with 2-3 neighbors survives
					// 2. Dead cell with exactly 3 neighbors becomes alive
					// 3. All other cells die or stay dead
				if (isAlive) {
					nextGeneration[index] = true;
					if(count >= 2 && count <= 3) { DrawRectangle((int)(x * cellWidth), (int)(y * cellHeight), cellWidth, cellHeight, WHITE); }
					else { nextGeneration[index] = false; }
				}
				else {
					if (count == 3) {
						isAlive = true;
						nextGeneration[index] = true;
						DrawRectangle((int)(x * cellWidth), (int)(y * cellHeight), cellWidth, cellHeight, WHITE);
					}
					else { nextGeneration[index] = false; }
				}
			}
		}

		// draw some text using the default font
		DrawText("Space: Randomize", 40,20,20,WHITE);
		DrawFPS(10, 40);
		
		// end the frame and get ready for the next one  (display frame, poll input, etc...)
		EndDrawing();

		currentGeneration = nextGeneration;
	}

	// destroy the window and cleanup the OpenGL context
	CloseWindow();
	return 0;
}


/*
for (int y = 0; y < gridHeight; y++) {
			for (int x = 0; x < gridWidth; x++) {
				if (ReadCell(x, y, currentGeneration)) {
					DrawRectangle((int)(x * cellWidth), (int)(y * cellHeight), cellWidth, cellHeight, WHITE);
				}
			}
		}
*/
