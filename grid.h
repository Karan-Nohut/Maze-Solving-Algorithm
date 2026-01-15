#ifndef GRID_H
#define GRID_H

struct robotInfo {
    int x;
    int y;
    int gridSize;
    int direction;
    int *gridptr;
    int numFlags;
    int numDroppedFlags;
};

extern int canvasSize;
extern int corners;

void randomiseGrid(struct robotInfo *robotPos, int *grid);
void drawGrid(struct robotInfo *robotPos);
int markerCount(int amountOfMarkers);

#endif