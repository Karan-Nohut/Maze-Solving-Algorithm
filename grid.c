#include <stdio.h>
#include "graphics.h"
#include <stdlib.h>
#include <time.h>
#include "grid.h"

//Global Variables
int canvasSize = 750;
int corners = 1; //Indicates whether the robot should drop markers in corners

int markerCount(int amountOfMarkers){
    static int heldMarkers = 0;
    heldMarkers += amountOfMarkers; //Returns the total number of markers and can also increment when needed
    return heldMarkers;
}

void randomiseGrid(struct robotInfo *robotPos, int* grid) { // Meaining of cell values: 0 = empty, 1 = block, 2 = robot, 3 = flag
    srand(time(NULL));

    for (int i = 0; i < robotPos->gridSize; i++) {
        for (int j = 0; j < robotPos->gridSize; j++) {
            int r = rand() % 100;
            if (r < 84) { //12% chance for a wall, 4% chance for a marker
                continue;
            } 
            else if (r < 96) {
                grid[i * robotPos->gridSize + j] = 1;
            } 
            else {
                grid[i * robotPos->gridSize + j] = 3;
                robotPos->numFlags++;
            }
        }
    }

    if (robotPos->numFlags == 0) {
        int flagX = rand() % robotPos->gridSize;
        int flagY = rand() % robotPos->gridSize;
        grid[flagY * robotPos->gridSize + flagX] = 3;
        robotPos->numFlags = 1;
    }

    int robotX;
    int robotY;

    do {
        robotX = rand() % robotPos->gridSize;
        robotY = rand() % robotPos->gridSize;
    } while (grid[robotY * robotPos->gridSize + robotX] == 3);

    grid[robotY * robotPos->gridSize + robotX] = 2;
}

void drawGrid(struct robotInfo *robotPos){
    srand(time(NULL)); //Use time to generate a random time for the grids size
    setWindowSize(canvasSize, canvasSize);
    robotPos->x = 0;
    robotPos->y = 0;
    robotPos->numDroppedFlags = 0;
    robotPos->numFlags = 0; 
    int gridSize = (rand() % 9) + 6;;
    int *grid = calloc(gridSize * gridSize, sizeof(int)); //Ensure grid is not lost when function terminates and initialise all cells to 0 (empty cell)
    int squareSize = 50 * gridSize;
    robotPos->gridSize = gridSize;
    randomiseGrid(robotPos, grid);

    background(); //Draw the grid depending on the random grid size
    for(int i = 0; i < gridSize; i ++){
        drawRect(((canvasSize-squareSize) / 2) + 50*i, ((canvasSize-squareSize) / 2) + 50*i, squareSize - 50*i, squareSize - 50*i);
        drawRect(((canvasSize-squareSize) / 2), ((canvasSize-squareSize) / 2), squareSize - 50*i, squareSize - 50*i);
    }
    for(int i = 0; i < gridSize; i++){ //Fill each cell with a circle, triangle, or square depending on if there is a flag, block, or robot in the cell
        for(int j = 0; j < gridSize; j++){
            switch(grid[i* robotPos->gridSize + j]){
                case 1:
                    background();
                    setColour(black);
                    fillRect(((canvasSize-squareSize) / 2) +50*j,((canvasSize-squareSize) / 2) +50*i,50,50);
                    break;
                case 2:
                    foreground();
                        robotPos->x = j;
                        robotPos->y = i;
                        robotPos->direction = 0;
                        int x0 = ((canvasSize - squareSize) / 2) + 50*j + 25;
                        int x1 = ((canvasSize - squareSize) / 2) + 50*j + 10;
                        int x2 = ((canvasSize - squareSize) / 2) + 50*j + 40;
                        int y0 = ((canvasSize - squareSize) / 2) + 50*i + 10;
                        int y1 = ((canvasSize - squareSize) / 2) + 50*i + 40;
                        int y2 = y1;
                        setColour(red);
                        fillArc(x0 - 3 ,y0 - 3,6,6,0,360);
                        setColour(blue);
                        fillPolygon(3, (int[]){x0, x1, x2}, (int[]){y0, y1, y2});
                        break;
                case 3:
                    background();
                    setColour(gray);
                    fillArc(((canvasSize-squareSize) / 2) + 50*j + 5,((canvasSize-squareSize) / 2) + 50*i + 5,40,40,0,360);
                    break;
                }
        }
    }
    robotPos->gridptr = grid;
}