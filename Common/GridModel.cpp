
#include "GridModel.h"

GridModel::GridModel()
{
    reset();
}

bool GridModel::isSelected(int row, int col) const
{
    if (row < 0 || row >= GRID_SIZE ||
        col < 0 || col >= GRID_SIZE)
    {
        return false;
    }

    return _selected[row][col];
}

void GridModel::setSelected(int row, int col, bool selected)
{
    if (row < 0 || row >= GRID_SIZE ||
        col < 0 || col >= GRID_SIZE)
    {
        return;
    }

    _selected[row][col] = selected;
}

void GridModel::toggleSelected(int row, int col)
{
    if (row < 0 || row >= GRID_SIZE ||
        col < 0 || col >= GRID_SIZE)
    {
        return;
    }

    _selected[row][col] = !_selected[row][col];
}

void GridModel::reset()
{
    for (int row = 0; row < GRID_SIZE; row++)
    {
        for (int col = 0; col < GRID_SIZE; col++)
        {
            _selected[row][col] = false;
        }
    }
}
