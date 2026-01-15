#include <stdio.h>
#include "graphics.h"
#include <stdlib.h>
#include <time.h>
#include "grid.h"
#include "drawGridStage5.h"
#include <setjmp.h>

static jmp_buf J; // Jump buffer for exiting when all flags are collected

void update(struct robotInfo *robotPos, int moveX, int moveY, int limit){ // Animate the robot moving step-by-step in the given direction, if 'limit' == 1, don't move just show direction change
    foreground();

    int baseX = ((canvasSize - robotPos->gridSize * 50) / 2) + 50 * robotPos->x; //Calculate base pixel position of robot
    int baseY = ((canvasSize - robotPos->gridSize * 50) / 2) + 50 * robotPos->y;

    switch(robotPos->direction){ //Animate the robot moving in the direction it is facing
        case 0:
            for(int i = 0; i < limit; i++){
            clear();
            if(markerCount(0) > 0){ //Draw a marker alongside the robot if it is holding any markers
                setColour(gray);
                fillArc(baseX + 10 + (moveX * i), baseY + 10 + (moveY * i),30,30,0,360);
            }
            int x0 = baseX + 25 + (moveX * i);
            int x1 = baseX + 10 + (moveX * i);
            int x2 = baseX + 40 + (moveX * i);
            int y0 = baseY + 10 + (moveY * i);
            int y1 = baseY + 40 + (moveY * i);
            int y2 = y1;
            setColour(red);
            fillArc(x0 - 3 ,y0 - 3,6,6,0,360);
            setColour(blue);
            fillPolygon(3, (int[]){x0, x1, x2}, (int[]){y0, y1, y2});
            sleep(1);
        }
            break;
        case 1:
            for(int i = 0; i < limit; i++){
            clear();
            if(markerCount(0) > 0){
                setColour(gray);
                fillArc(baseX + 10 + (moveX * i), baseY + 10 + (moveY * i),30,30,0,360);
            }
            int x0 = baseX + 40 + (moveX * i);
            int x1 = baseX + 10 + (moveX * i);
            int x2 = baseX + 10 + (moveX * i);
            int y0 = baseY + 25 + (moveY * i);
            int y1 = baseY + 40 + (moveY * i);
            int y2 = baseY + 10 + (moveY * i);
            setColour(red);
            fillArc(x0 - 3 ,y0 - 3,6,6,0,360);
            setColour(blue);
            fillPolygon(3, (int[]){x0, x1, x2}, (int[]){y0, y1, y2});
            sleep(1);
        }
            break;
        case 2:
            for(int i = 0; i < limit; i++){
            clear();
            if(markerCount(0) > 0){
                setColour(gray);
                fillArc(baseX + 10 + (moveX * i), baseY + 10 + (moveY * i),30,30,0,360);
            }
            int x0 = baseX + 25 + (moveX * i);
            int x1 = baseX + 40 + (moveX * i);
            int x2 = baseX + 10 + (moveX * i);
            int y0 = baseY + 40 + (moveY * i);
            int y1 = baseY + 10 + (moveY * i);
            int y2 = y1;
            setColour(red);
            fillArc(x0 - 3 ,y0 - 3,6,6,0,360);
            setColour(blue);
            fillPolygon(3, (int[]){x0, x1, x2}, (int[]){y0, y1, y2});
            sleep(1);
        }
            break;
        case 3:
            for(int i = 0; i < limit; i++){
            clear();
            if(markerCount(0) > 0){
                setColour(gray);
                fillArc(baseX + 10 + (moveX * i), baseY + 10 + (moveY * i),30,30,0,360);
            }
            int x0 = baseX + 10 + (moveX * i);
            int x1 = baseX + 40 + (moveX * i);
            int x2 = baseX + 40 + (moveX * i);
            int y0 = baseY + 25 + (moveY * i);
            int y1 = baseY + 40 + (moveY * i);
            int y2 = baseY + 10 + (moveY * i);
            setColour(red);
            fillArc(x0 - 3 ,y0 - 3,6,6,0,360);
            setColour(blue);
            fillPolygon(3, (int[]){x0, x1, x2}, (int[]){y0, y1, y2});
            sleep(1);
        }
            break;
    }
    robotPos->x += moveX;
    robotPos->y += moveY;
}

int canMoveForward(struct robotInfo *robotPos){
    int* temp = robotPos->gridptr;
    switch(robotPos->direction){ //Check if the cell in front of the robot is blocked or out of bounds using Pointer arithmetic
        case 0:
            if((*(robotPos->gridptr + ((robotPos->y - 1) * robotPos->gridSize + robotPos->x)) == 1) || robotPos->y == 0) {
                return 0;
            }
            break;

        case 1:
            if((*(robotPos->gridptr + (robotPos->y * robotPos->gridSize + (robotPos->x + 1))) == 1) || robotPos->x == robotPos->gridSize - 1) {
                return 0;
            }
            break;

        case 2:
            if((*(robotPos->gridptr + ((robotPos->y + 1) * robotPos->gridSize + robotPos->x)) == 1) || robotPos->y == robotPos->gridSize - 1){
                return 0;
            }
            break;

        case 3:
            if((*(robotPos->gridptr + (robotPos->y * robotPos->gridSize + (robotPos->x - 1))) == 1) || robotPos->x == 0) {
                return 0;
            }
            break;
    }

return 1;

}

int atMarker(struct robotInfo *robotPos){
    if(*(robotPos->gridptr + (robotPos->y * (robotPos->gridSize) + robotPos->x)) == 3){
        return 1;
    }
    return 0;
}

void dropMarkerLogic(struct robotInfo *robotPos, int baseX, int baseY){
    robotPos->numDroppedFlags += markerCount(0); //Increment number of dropped flags by however many markers the robot is holding
    int heldMarkers = markerCount(0);
    markerCount(-heldMarkers); //Set held markers to 0
    fillArc(baseX + 5, baseY + 5, 40, 40, 0, 360);
}

void dropMarker(struct robotInfo *robotPos){
    background();
    setColour(green);
    int baseX = ((canvasSize - robotPos->gridSize * 50) / 2) + 50 * robotPos->x;
    int baseY = ((canvasSize - robotPos->gridSize * 50) / 2) + 50 * robotPos->y;

    if(markerCount(0) > 0){ //Drop markers if the robot is holding any markers and is in a corner
        if(robotPos->x == 0 && robotPos->y == 0){
            dropMarkerLogic(robotPos, baseX, baseY);
        }
        else if(robotPos->x == 0 && robotPos->y == robotPos->gridSize - 1){
            dropMarkerLogic(robotPos, baseX, baseY);
        }
        else if(robotPos->x == robotPos->gridSize - 1 && robotPos->y == 0){
            dropMarkerLogic(robotPos, baseX, baseY);
        }
        else if(robotPos->x == robotPos->gridSize - 1 && robotPos->y == robotPos->gridSize - 1){
            dropMarkerLogic(robotPos, baseX, baseY);
        }
    }
}

void pickUpMarker(struct robotInfo *robotPos){
    *(robotPos->gridptr + (robotPos->y * (robotPos->gridSize) + robotPos->x)) = 0; //Set the cell the robot is on to empty (0) if there is a marker using Pointer arithmetic
    background();
    background();
    setColour(white);
    fillArc(((canvasSize - robotPos->gridSize * 50) / 2) + 50 * robotPos->x + 5, ((canvasSize - robotPos->gridSize * 50) / 2) + 50 * robotPos->y + 5, 40, 40, 0, 360);
    markerCount(1);
}

void moveForward(struct robotInfo *robotPos){
    sleep(50);
    background();
    setColour(blue);
    int baseX = ((canvasSize - robotPos->gridSize * 50) / 2) + 50 * robotPos->x;
    int baseY = ((canvasSize - robotPos->gridSize * 50) / 2) + 50 * robotPos->y;
    fillRect(baseX + 20, baseY + 20, 10, 10);
    
    if(canMoveForward(robotPos) == 1){ //Checks which position the robot is facing to move forward in that direction
        switch(robotPos->direction){
            case 0:
                update(robotPos, 0, -1, 50);
                break;
            case 1:
                update(robotPos, 1, 0, 50);
                break;
            case 2:
                update(robotPos, 0, 1, 50);
                break;
            case 3:
                update(robotPos, -1, 0, 50);
                break;
        }
    }
    else{
        update(robotPos, 0, 0, 1); //Redraw robot in same position to show rotation
    }
}

void rotate90(struct robotInfo *robotPos){
    robotPos->direction = (((robotPos->direction + 1) % 4) + 4) % 4; //Ensure direction stays positive and within 0-3
}

void rotateTo(struct robotInfo *robotPos, int targetDir) {
    targetDir = ((targetDir % 4) + 4) % 4;
    while (robotPos->direction != targetDir) { //Rotate 90 degrees clockwise until target direction is reached
        rotate90(robotPos);
    }
}

void exploreDFS(struct robotInfo *robotPos, int *visited) {
    int curIndex = robotPos->x + robotPos->y * robotPos->gridSize;

    visited[curIndex] = 1;

    if (atMarker(robotPos)) {
        pickUpMarker(robotPos);
    }

    dropMarker(robotPos);

    if (robotPos->numDroppedFlags == robotPos->numFlags) { //If all flags are collected, exit the program by jumping to main, skipping the remaining backtracking and exploring in the recursive calls
        longjmp(J, 1);
    }
    else if(!corners && markerCount(0) == robotPos->numFlags){ //If in stage5 grid, which has no corners, jump to main when all markers are collected
        longjmp(J, 1);
    }

    for (int i = 0; i < 4; i++) { //Explore all adjacent cells to the current cell
        int nextX = robotPos->x;
        int nextY = robotPos->y;

        switch(i){
            case 0:
                nextY = robotPos->y - 1;
                break;
            case 1:
                nextX = robotPos->x + 1;
                break;
            case 2:
                nextY = robotPos->y + 1;
                break;
            case 3:
                nextX = robotPos->x - 1;
                break;
        }

        if (nextX < 0 || nextY < 0 || nextX >= robotPos->gridSize || nextY >= robotPos->gridSize) { //Check if the next cell is out of bounds
            continue;
        }

        int nextIndex = nextX + nextY * robotPos->gridSize;

        if (visited[nextIndex] || *(robotPos->gridptr + nextIndex) == 1) { //Skip cells that are already visited or blocked cells
            continue;
        }

        struct robotInfo *beforeMove = robotPos; //Rotate and move to the next cell
        rotateTo(robotPos, i);
        moveForward(robotPos);

        exploreDFS(robotPos, visited); // Use recursion to explore neighboring cells neighbours, and when recursive calls are done, meaning there are no unvisited neighbours, backtrack

        int cameFromDir; //Save the direction in the opposite direction to the movement for backtracking
        cameFromDir = (i + 2) % 4;
        rotateTo(robotPos, cameFromDir);
        moveForward(robotPos);
    }
} 

void main(void)
{
    struct robotInfo robotPos;
    drawGrid(&robotPos);
    int *visited = calloc(robotPos.gridSize * robotPos.gridSize, sizeof(int)); //Use calloc to initialise all cells to 0 meaning unvisited

    if (setjmp(J) == 0) {
        exploreDFS(&robotPos, visited);
    } 
    else {
        return;
    }
    if(corners){
        if (markerCount(0) > 0) { //Search grid again if the robot is still holding markers after the first pass, meaning the robot explored the corners before it picked up all flags
            for (int i = 0; i < robotPos.gridSize * robotPos.gridSize; i++) {
                visited[i] = 0;
            }
            if (setjmp(J) == 0) {
                exploreDFS(&robotPos, visited);
            }
        }
    }
}