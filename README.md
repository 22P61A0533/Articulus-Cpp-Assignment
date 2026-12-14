# C++ Software Engineer Assignment

## Project Overview
This assignment contains two interactive C++ applications developed using the provided Visual Studio skeleton project.

## Development Environment
- Operating System: Windows
- IDE: Microsoft Visual Studio
- Programming Language: C++
- Graphics Library: GLUT provided with the skeleton project

## Problem 1: Circle Rasterization
- Displays a 20x20 grid of gray points.
- Allows the user to draw a circle using mouse dragging.
- Highlights nearby grid points in blue.
- Displays the original circle in thick blue.
- Displays inner and outer circles in thin red.
- A new circle resets the previous selection.

## Problem 2: Best-Fit Circle
- Displays a 20x20 grid.
- Allows users to select and deselect points.
- Press G to calculate and display the best-fit circle.
- Press C to clear selected points.

## Extra Credit: Best-Fit Ellipse
- Press E to calculate and display the fitted ellipse.
- The ellipse is displayed in green.
- Uses algebraic least-squares ellipse fitting.

## How to Build and Run

Prerequisites:
- Windows
- Microsoft Visual Studio
- Desktop development with C++ workload

For each problem:
1. Open the corresponding Assignment.sln file in Visual Studio.
2. Select Debug configuration and the supported platform (Win32, if applicable).
3. Select Build → Rebuild Solution.
4. After a successful build, press Ctrl + F5 to run the application.

## Controls

### Problem 1
- Hold the left mouse button and drag to draw a circle.

### Problem 2
- Left mouse click: Select or deselect a point.
- G: Display the best-fit circle.
- C: Clear selected points.
- E: Display the best-fit ellipse.

## Dependencies
Uses the GLUT files supplied with the original Visual Studio skeleton project.

## Known Limitations
The ellipse fitting method uses algebraic least squares. Results depend on the distribution of selected points, and invalid or degenerate selections may not produce an ellipse.