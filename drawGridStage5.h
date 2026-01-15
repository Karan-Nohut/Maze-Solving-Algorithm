#ifndef drawGridStage5_H
#define drawGridStage5_H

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

void drawGridStage5(struct robotInfo *robotPos);
void drawGrid(struct robotInfo *robotPos);
int markerCount(int amountOfMarkers);

#endif