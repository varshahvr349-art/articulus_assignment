
#include "MyCanvas.h"
#include "GeometryUtils.h"

#include <iostream>
#include <cmath>
#include <cstdlib>

MyCanvas::MyCanvas()
    : _fitCenterX(0.0f),
    _fitCenterY(0.0f),
    _fitRadius(0.0f),
    _hasBestFitCircle(false)
{
    // Initialize all grid points as unselected.
    _grid.reset();
}

MyCanvas::~MyCanvas()
{
}

void MyCanvas::display()
{
    clear();

    float cellWidth = (float)_width / GridModel::GRID_SIZE;
    float cellHeight = (float)_height / GridModel::GRID_SIZE;

    // Step 1: Draw the base grid and selected points.
    for (int row = 0; row < GridModel::GRID_SIZE; row++)
    {
        for (int col = 0; col < GridModel::GRID_SIZE; col++)
        {
            int x = (int)((col + 0.5f) * cellWidth);
            int y = (int)((row + 0.5f) * cellHeight);

            if (_grid.isSelected(row, col))
            {
                // Selected points are blue.
                drawPoint(x, y, 0, 0, 255);
            }
            else
            {
                // Unselected points are gray.
                drawPoint(x, y, 127, 127, 127);
            }
        }
    }

    // Step 2: Draw the calculated best-fit circle.
    if (_hasBestFitCircle)
    {
        drawCircle(
            (GLint)(_fitCenterX + 0.5f),
            (GLint)(_fitCenterY + 0.5f),
            (GLuint)(_fitRadius + 0.5f),
            0, 0, 255
        );
    }

    swapBuffers();
}

void MyCanvas::onMouseButton(
    int button, int state, int x, int y)
{
    if (button != GLUT_LEFT_BUTTON || state != GLUT_DOWN)
        return;

    float cellWidth = (float)_width / GridModel::GRID_SIZE;
    float cellHeight = (float)_height / GridModel::GRID_SIZE;

    int col = (int)(x / cellWidth);
    int row = (int)(y / cellHeight);

    // Check whether the click is inside the grid.
    if (row >= 0 && row < GridModel::GRID_SIZE &&
        col >= 0 && col < GridModel::GRID_SIZE)
    {
        // Select or deselect the clicked point.
        _grid.toggleSelected(row, col);

        // Previous fitted circle is no longer valid.
        _hasBestFitCircle = false;
    }

    refresh();
}

void MyCanvas::onMouseMotion(int x, int y)
{
    // Problem 2 does not require mouse dragging.
    // Points are selected using mouse clicks.
}

void MyCanvas::onKeyboard(unsigned char key, int x, int y)
{
    // ESC: Exit application.
    if (key == 27)
    {
        exit(0);
    }

    // G: Calculate the best-fit circle.
    else if (key == 'g' || key == 'G')
    {
        calculateBestFitCircle();
    }

    // C: Clear all selected points.
    else if (key == 'c' || key == 'C')
    {
        _grid.reset();

        _hasBestFitCircle = false;

        std::cout << "All points cleared." << std::endl;
    }

    refresh();
}

void MyCanvas::calculateBestFitCircle()
{
    double sumX = 0.0;
    double sumY = 0.0;
    int count = 0;

    double cellWidth = (double)_width / GridModel::GRID_SIZE;
    double cellHeight = (double)_height / GridModel::GRID_SIZE;

    // Step 1: Calculate the average position.
    for (int row = 0; row < GridModel::GRID_SIZE; row++)
    {
        for (int col = 0; col < GridModel::GRID_SIZE; col++)
        {
            if (_grid.isSelected(row, col))
            {
                sumX += (col + 0.5) * cellWidth;
                sumY += (row + 0.5) * cellHeight;
                count++;
            }
        }
    }

    if (count < 3)
    {
        std::cout << "Select at least 3 points." << std::endl;
        _hasBestFitCircle = false;
        return;
    }

    double meanX = sumX / count;
    double meanY = sumY / count;

    // Step 2: Find a scale for coordinate normalization.
    double scale = 0.0;

    for (int row = 0; row < GridModel::GRID_SIZE; row++)
    {
        for (int col = 0; col < GridModel::GRID_SIZE; col++)
        {
            if (_grid.isSelected(row, col))
            {
                double x = (col + 0.5) * cellWidth - meanX;
                double y = (row + 0.5) * cellHeight - meanY;

                double distance = GeometryUtils::distance(
                    x, y, 0.0, 0.0);

                if (distance > scale)
                    scale = distance;
            }
        }
    }

    if (scale < 1e-10)
    {
        std::cout << "Invalid selected points." << std::endl;
        _hasBestFitCircle = false;
        return;
    }

    // Step 3: Build normalized least-squares equations.
    double sx2 = 0.0;
    double sy2 = 0.0;
    double sxy = 0.0;
    double sx = 0.0;
    double sy = 0.0;
    double sxq = 0.0;
    double syq = 0.0;
    double sq = 0.0;

    for (int row = 0; row < GridModel::GRID_SIZE; row++)
    {
        for (int col = 0; col < GridModel::GRID_SIZE; col++)
        {
            if (_grid.isSelected(row, col))
            {
                double x = ((col + 0.5) * cellWidth - meanX) / scale;
                double y = ((row + 0.5) * cellHeight - meanY) / scale;

                double q = x * x + y * y;

                sx += x;
                sy += y;
                sx2 += x * x;
                sy2 += y * y;
                sxy += x * y;

                sxq += x * q;
                syq += y * q;
                sq += q;
            }
        }
    }

    double matrix[3][4] = {
        { sx2, sxy, sx, -sxq },
        { sxy, sy2, sy, -syq },
        { sx, sy, (double)count, -sq }
    };

    // Step 4: Gaussian elimination with partial pivoting.
    for (int i = 0; i < 3; i++)
    {
        int pivot = i;

        for (int j = i + 1; j < 3; j++)
        {
            if (std::fabs(matrix[j][i]) >
                std::fabs(matrix[pivot][i]))
            {
                pivot = j;
            }
        }

        if (std::fabs(matrix[pivot][i]) < 1e-10)
        {
            std::cout
                << "Points are collinear or nearly collinear."
                << std::endl;

            _hasBestFitCircle = false;
            return;
        }

        // Swap pivot row.
        for (int j = 0; j < 4; j++)
        {
            double temp = matrix[i][j];
            matrix[i][j] = matrix[pivot][j];
            matrix[pivot][j] = temp;
        }

        double divisor = matrix[i][i];

        for (int j = i; j < 4; j++)
            matrix[i][j] /= divisor;

        // Eliminate other rows.
        for (int k = 0; k < 3; k++)
        {
            if (k == i)
                continue;

            double factor = matrix[k][i];

            for (int j = i; j < 4; j++)
                matrix[k][j] -= factor * matrix[i][j];
        }
    }

    // Step 5: Calculate normalized circle.
    double A = matrix[0][3];
    double B = matrix[1][3];
    double C = matrix[2][3];

    double radiusSquared =
        (A * A + B * B) / 4.0 - C;

    if (!std::isfinite(radiusSquared) || radiusSquared <= 0.0)
    {
        std::cout << "Invalid circle radius." << std::endl;
        _hasBestFitCircle = false;
        return;
    }

    double centerU = -A / 2.0;
    double centerV = -B / 2.0;
    double radius = std::sqrt(radiusSquared);

    // Step 6: Convert back to canvas coordinates.
    _fitCenterX = (float)(meanX + scale * centerU);
    _fitCenterY = (float)(meanY + scale * centerV);
    _fitRadius = (float)(scale * radius);

    _hasBestFitCircle = true;

    std::cout << "Best-fit circle calculated!" << std::endl;

    std::cout << "Center: (" << _fitCenterX
        << ", " << _fitCenterY << ")" << std::endl;

    std::cout << "Radius: " << _fitRadius << std::endl;
}
