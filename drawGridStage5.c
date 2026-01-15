#include <stdio.h>
#include "graphics.h"
#include <stdlib.h>
#include <time.h>
#include "grid.h"

//Global Variables
int canvasSize = 900;
int corners = 0; //Indicates whether the robot should drop markers in corners, and since corners are inaccessible its 0

int markerCount(int amountOfMarkers){
    static int heldMarkers = 0;
    heldMarkers += amountOfMarkers; //Returns the total number of markers and can also increment when needed
    return heldMarkers;
}

void stage5Grid(struct robotInfo *robotPos, int *grid){
    srand(time(NULL));
    int emptyCells[17 * 17][2];
    int emptyCount = 0;

    for(int i = 0; i < 17; i++){ //Make the edges of the grid into walls to make the empty cells resemble a circle
        for(int j = 0; j < 17; j++){
            grid[i * 17 + j] = 0;
            if(i == 0 || j == 0 || i == 16 || j == 16){ 
                grid[i * 17 + j] = 1; 
            }
            else if((i == 1 || i == 15) && (j <= 6 || j >= 10)){
                grid[i * 17 + j] = 1;
            }
            else if((i == 2 || i == 14) && (j <= 3 || j >= 13)){
                grid[i * 17 + j] = 1;
            }
            else if((i == 3 || i == 13) && (j <= 2 || j >= 14)){
                grid[i * 17 + j] = 1;
            }
            else if((i == 4 || i == 5 || i == 6 || i == 10 || i == 11 || i == 12) && (j <= 1 || j >= 15)){
                grid[i * 17 + j] = 1;
            }

            if(grid[i * 17 + j] == 0){
                emptyCells[emptyCount][0] = i;
                emptyCells[emptyCount][1] = j;
                emptyCount += 1;
            }
        }
    }

    if(emptyCount > 0){ //Place the robot in a random empty cell
        int robotIndex = rand() % emptyCount;
        int emptyY = emptyCells[robotIndex][0];
        int emptyX = emptyCells[robotIndex][1];
        grid[emptyY * 17 + emptyX] = 2;
        robotPos->x = emptyX;
        robotPos->y = emptyY;
    }

    for(int k = 0; k < emptyCount; k++){ //Randomly assign empty cells to walls or markers
        int i = emptyCells[k][0];
        int j = emptyCells[k][1];

        if(grid[i * 17 + j] != 0){
            continue;
        }

        int r = rand() % 100;
        if (r < 83) { //10% chance for a wall, 7% chance for a marker
            continue;
        } 
        else if (r < 93) {
            grid[i * 17 + j] = 1;
        } 
        else {
            grid[i * 17 + j] = 3;
            robotPos->numFlags++;
        }
    }

    if(robotPos->numFlags == 0){ //Ensure at least one marker is placed
        int remainingEmptyCells[17 * 17][2];
        int remainingEmptyCellCount = 0;

        for(int i = 0; i < 17; i++){
            for(int j = 0; j < 17; j++){
                if(grid[i * 17 + j] == 0){ 
                    remainingEmptyCells[remainingEmptyCellCount][0] = i;
                    remainingEmptyCells[remainingEmptyCellCount][1] = j;
                    remainingEmptyCellCount += 1;
                }
            }
        }

        if(remainingEmptyCellCount > 0){
            int pick = rand() % remainingEmptyCellCount;
            int remainingEmptyY = remainingEmptyCells[pick][0];
            int remainingEmptyX = remainingEmptyCells[pick][1];
            grid[remainingEmptyY * 17 + remainingEmptyX] = 3;
            robotPos->numFlags = 1;
        }
    }
}

void drawGrid(struct robotInfo *robotPos){
    setWindowSize(canvasSize, canvasSize);
    robotPos->x = 0;
    robotPos->y = 0;
    robotPos->numDroppedFlags = 0;
    robotPos->numFlags = 0; 
    int gridSize = 17; //Size of square set to 17 to ensure enough space to draw out obstacles to create a circle like grid with each cell being 50x50 pixels in size
    int *grid = calloc(gridSize * gridSize, sizeof(int)); //Ensure grid is not lost when function terminates and initialise all cells to 0 (empty cell)
    int squareSize = 50 * gridSize;
    robotPos->gridSize = gridSize;
    stage5Grid(robotPos, grid);

    background();
    for(int i = 0; i < gridSize; i++){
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