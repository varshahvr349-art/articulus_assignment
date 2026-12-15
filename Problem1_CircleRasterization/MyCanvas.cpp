
#include "MyCanvas.h"
#include "GeometryUtils.h"

#include <iostream>
#include <cmath>
#include <cstdlib>
#include <limits>

MyCanvas::MyCanvas()
    : _centerX(0),
    _centerY(0),
    _radius(0.0f),
    _isDragging(false),
    _hasCircle(false),
    _innerRadius(0.0f),
    _outerRadius(0.0f)
{
    // GridModel initializes all points as unselected.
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

    // Draw the base grid and selected points.
    for (int row = 0; row < GridModel::GRID_SIZE; row++)
    {
        for (int col = 0; col < GridModel::GRID_SIZE; col++)
        {
            int x = (int)((col + 0.5f) * cellWidth);
            int y = (int)((row + 0.5f) * cellHeight);

            if (_grid.isSelected(row, col))
            {
                drawPoint(x, y, 0, 0, 255);
            }
            else
            {
                drawPoint(x, y, 127, 127, 127);
            }
        }
    }

    // Draw the inner and outer circles.
    if (_hasCircle)
    {
        drawCircle(_centerX, _centerY,
            (GLuint)(_innerRadius + 0.5f),
            255, 0, 0);

        drawCircle(_centerX, _centerY,
            (GLuint)(_outerRadius + 0.5f),
            255, 0, 0);

        // Original circle in blue.
        drawCircle(_centerX, _centerY,
            (GLuint)(_radius + 0.5f),
            0, 0, 255);
    }

    // Show temporary circle while dragging.
    if (_isDragging)
    {
        drawCircle(_centerX, _centerY,
            (GLuint)(_radius + 0.5f),
            0, 0, 255);
    }

    swapBuffers();
}

void MyCanvas::onMouseButton(
    int button, int state, int x, int y)
{
    if (button != GLUT_LEFT_BUTTON)
        return;

    // Start drawing a new circle.
    if (state == GLUT_DOWN)
    {
        _centerX = x;
        _centerY = y;
        _radius = 0.0f;

        _isDragging = true;
        _hasCircle = false;

        _innerRadius = 0.0f;
        _outerRadius = 0.0f;

        // Clear previous selections using GridModel.
        _grid.reset();
    }
    // Finish drawing the circle.
    else if (state == GLUT_UP && _isDragging)
    {
        _isDragging = false;
        _hasCircle = true;

        float cellWidth = (float)_width / GridModel::GRID_SIZE;
        float cellHeight = (float)_height / GridModel::GRID_SIZE;

        float tolerance = 0.5f *
            (cellWidth < cellHeight ? cellWidth : cellHeight);

        float minDistance = std::numeric_limits<float>::max();
        float maxDistance = 0.0f;
        int selectedCount = 0;

        // Find grid points near the circumference.
        for (int row = 0; row < GridModel::GRID_SIZE; row++)
        {
            for (int col = 0; col < GridModel::GRID_SIZE; col++)
            {
                float px = (col + 0.5f) * cellWidth;
                float py = (row + 0.5f) * cellHeight;

                float distance = (float)GeometryUtils::distance(
                    px, py, _centerX, _centerY);

                float error = std::fabs(distance - _radius);

                if (error <= tolerance)
                {
                    _grid.setSelected(row, col, true);
                    selectedCount++;

                    if (distance < minDistance)
                        minDistance = distance;

                    if (distance > maxDistance)
                        maxDistance = distance;
                }
            }
        }

        // Calculate inner and outer radii.
        if (selectedCount > 0)
        {
            _innerRadius = (minDistance < _radius)
                ? minDistance : _radius;

            _outerRadius = (maxDistance > _radius)
                ? maxDistance : _radius;
        }

        std::cout << "Selected points: "
            << selectedCount << std::endl;
    }

    refresh();
}

void MyCanvas::onMouseMotion(int x, int y)
{
    if (_isDragging)
    {
        // Calculate radius using shared geometry utility.
        _radius = (float)GeometryUtils::distance(
            x, y, _centerX, _centerY);

        refresh();
    }
}

void MyCanvas::onKeyboard(unsigned char key, int, int)
{
    if (key == 27)
    {
        exit(0);
    }
}
