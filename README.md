# Articulus – Software Engineer (C++) Assignment

## Project Overview

This assignment implements two circle-related graphics problems using C++, OpenGL, and GLUT.

The assignment contains two separate Visual Studio applications. Both applications display a 20 × 20 grid containing 400 points.

- **Problem 1 – Circle Rasterization:** Draws a circle and identifies grid points near its circumference.
- **Problem 2 – Best-Fit Circle:** Calculates a best-fit circle from user-selected grid points using the least-squares method.

Shared utility modules are used by both projects to improve code organization and reduce duplicate logic.

## Features

### Problem 1: Circle Rasterization

- Displays a 20 × 20 grid containing 400 points.
- Allows users to draw a circle using the mouse.
- Uses the initial mouse position as the exact circle center.
- Updates the circle radius while dragging.
- Identifies grid points close to the circle's circumference.
- Highlights selected grid points in blue.
- Displays the original circle in blue.
- Displays inner and outer boundary circles in red.
- Clears the previous selection when a new circle is drawn.

### Problem 2: Best-Fit Circle

- Allows users to select and deselect grid points using mouse clicks.
- Highlights selected points in blue.
- Calculates a best-fit circle using the algebraic least-squares method.
- Uses coordinate normalization to improve numerical stability.
- Uses Gaussian elimination with partial pivoting to solve the system of equations.
- Handles insufficient points and collinear or nearly collinear selections.
- Allows users to clear selected points and the calculated circle.

## Technologies Used

- C++
- OpenGL
- GLUT (OpenGL Utility Toolkit)
- Microsoft Visual Studio

## Project Structure

```text
Assignment/
│
├── README.md
│
├── Problem1_CircleRasterization/
│   ├── Problem1_CircleRasterization.sln
│   ├── Problem1_CircleRasterization.vcxproj
│   ├── main.cpp
│   ├── Canvas.h
│   ├── Canvas.cpp
│   ├── MyCanvas.h
│   ├── MyCanvas.cpp
│   ├── glut.h
│   ├── glut32.lib
│   └── glut32.dll
│
├── Problem2_BestFitCircle/
│   ├── Problem2_BestFitCircle.sln
│   ├── Problem2_BestFitCircle.vcxproj
│   ├── main.cpp
│   ├── Canvas.h
│   ├── Canvas.cpp
│   ├── MyCanvas.h
│   ├── MyCanvas.cpp
│   ├── glut.h
│   ├── glut32.lib
│   └── glut32.dll
│
├── Common/
│   ├── GridModel.h
│   ├── GridModel.cpp
│   ├── GeometryUtils.h
│   └── GeometryUtils.cpp
│
└── Documentation/
    ├── Algorithm_Explanation.pdf
    ├── Testing_Report.pdf
    └── Screenshots/
```

## Problem 1 – Circle Rasterization

### Implementation Details

The application implements an interactive circle rasterization system using a 20 × 20 grid.

The user draws a circle by clicking and dragging the mouse. The initial mouse position is considered the exact center of the circle. The radius is calculated using the Euclidean distance between the center and the current mouse position.

After the mouse button is released, the application checks every grid point and determines whether it lies sufficiently close to the circle's circumference.

The Euclidean distance is calculated using:

\[
d = \sqrt{(x-c_x)^2+(y-c_y)^2}
\]

A tolerance value based on the grid cell dimensions is used to identify points belonging to the circumference.

### Features

1. Displays 400 points arranged in a 20 × 20 grid.
2. Supports mouse-based circle drawing and real-time preview.
3. Calculates the circle radius using Euclidean distance.
4. Selects grid points based on their distance from the circumference.
5. Displays unselected points in gray and selected points in blue.
6. Draws the original circle in blue.
7. Draws inner and outer boundary circles in red based on the minimum and maximum distances of selected points.
8. Clears the previous selection when a new circle is started.

## Problem 2 – Best-Fit Circle

### Implementation Details

The application implements best-fit circle calculation using the algebraic least-squares method.

Users can select or deselect grid points by clicking them. When the user presses **G**, the application calculates a circle that best fits the selected points.

First, the mean coordinates of the selected points are calculated. The coordinates are then normalized to improve numerical stability.

Next, the normal equations for the least-squares circle fitting problem are constructed. The resulting 3 × 3 linear system is solved using Gaussian elimination with partial pivoting.

Finally, the calculated circle center and radius are converted back into the original canvas coordinate system and displayed.

### Features

1. Calculates the mean coordinates of the selected points.
2. Normalizes coordinates for numerical stability.
3. Constructs the least-squares normal equations.
4. Solves the equations using Gaussian elimination with partial pivoting.
5. Calculates the circle's center and radius.
6. Validates the result before displaying the circle.
7. Handles insufficient and degenerate point selections.

## Controls

### Problem 1 – Circle Rasterization

| Action | Control |
|---|---|
| Draw a circle | Left mouse button and drag |

### Problem 2 – Best-Fit Circle

| Action | Control |
|---|---|
| Select or deselect a point | Left mouse click |
| Calculate best-fit circle | Press `G` |
| Clear selected points and fitted circle | Press `C` |
| Exit application | Press `ESC` |

## Shared Modules

The `Common` folder contains reusable utility modules shared by both applications.

- **GridModel:** Maintains the selection status of grid points and provides selection, toggle, and reset operations.
- **GeometryUtils:** Provides common geometric operations, including Euclidean distance calculation and finite-value validation.

## Prerequisites

- Windows operating system
- Microsoft Visual Studio with the Desktop development with C++ workload
- C++ compiler
- OpenGL and GLUT dependencies included in the project

## Build and Run Instructions

The assignment contains two independent Visual Studio projects. Build and run them separately.

### Problem 1

1. Open `Problem1_CircleRasterization.sln` from the `Problem1_CircleRasterization` folder.
2. Select the Debug configuration and Win32 platform.
3. Build the solution using **Build → Build Solution**.
4. Run the application using **Debug → Start Without Debugging** or `Ctrl + F5`.

### Problem 2

1. Open `Problem2_BestFitCircle.sln` from the `Problem2_BestFitCircle` folder.
2. Select the Debug configuration and Win32 platform.
3. Build the solution using **Build → Build Solution**.
4. Run the application using **Debug → Start Without Debugging** or `Ctrl + F5`.

## Testing

Both mandatory problems were implemented and tested.

### Problem 1

- Tested small and large circles.
- Tested circles near the edges and corners.
- Verified grid-point selection.
- Verified that drawing a new circle clears the previous selection.

### Problem 2

- Tested selecting and deselecting points.
- Tested best-fit circle calculation.
- Tested selections containing fewer than three points.
- Tested collinear point selections.
- Tested clearing selected points and the fitted circle.

**Build Verification:** Both Visual Studio projects build successfully and run independently.

## Documentation

Additional documentation is available in the `Documentation` folder:

- `Algorithm_Explanation.pdf` – Explains the algorithms and implementation approach.
- `Testing_Report.pdf` – Contains test cases, expected results, actual results, and test status.
- `Screenshots/` – Contains application screenshots.

## Conclusion

Both mandatory problems of the Articulus C++ assignment have been implemented and tested successfully.

The assignment demonstrates  geometric calculations, least-squares circle fitting, numerical methods, mouse and keyboard interaction, and OpenGL/GLUT rendering.
