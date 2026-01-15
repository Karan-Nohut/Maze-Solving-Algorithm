Source File Overview:
    robotMain.c:
        Contains the main exploration algorithm, robot movement logic, and recursive DFS search
    grid.c:
        Generates and draws a random square grid
    drawGridStage5.c:
        Generates and draws the circular maze for Stage 5

How the program works:
    The program stores the maze in a 2D array generated in grid.c or drawGridStage5.c depending on the chosen maze type.
    The grid is stored in the struct robotInfo, which also stores key data such as the robots x and y position, heldMarkers, and more, a pointer is created pointing to robotPos of struct robotInfo, and is passed from function to function to change needed variables.
    The positions of the markers and obstacles are stored in robotPos, however, the robot never accesses their locations and only knows what it has encountered and what it is looking at, this information is used to keep track of where the robot is, and is looking, as well as to draw the grid.
    The robot explores the grid and picks up markers and drops them in the corners, there may be more markers than corners, and therefore multiple markers may be dropped into one corner.
    The robot used a recursive DFS exploration function to explore the maze until a deadend, before backtracking and continuing the search.
    Once a termination condition is met, the longjmp from setjmp.h is used to terminate the recursive calls and jump back to main.

Definition of a Corner / Termination:
    I have defined the corners of the grid to be the standard four corners of a square, which would be positions [0][0], [0][gridSize - 1], [gridSize - 1][0], and [gridSize - 1][gridSize - 1].
    However, the drawGridStage5 arena drawn is circular, and therefore the corners are inaccessible meaning the markers cannot be dropped there.
    If corners = 1, then the program was run with grid.c, which means the robot can drop the markers in the corners, and therefore terminates the program when all markers all placed in a corner
    if corners = 0, then the program was run with drawGridStage5.c, which means there are no corners to drop markers on, and therefore should terminate once all markers are picked up

Compiling and Running:
    Random Square Grid:
        gcc robotMain.c grid.c graphics.c -o robotMain -lm
    
    Stage 5 Circular Grid:
        gcc robotMain.c drawGridStage5.c graphics.c -o robotMain -lm

    Running Either File:
        ./robotMain | java -jar drawapp-4.5.jar

Note: All source files must be in the same directory as graphics.h / graphics.c / drawapp-4.5.jar
