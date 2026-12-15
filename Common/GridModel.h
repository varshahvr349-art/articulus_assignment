
#ifndef GRID_MODEL_H
#define GRID_MODEL_H

class GridModel
{
public:
    static const int GRID_SIZE = 20;
    static const int TOTAL_POINTS = GRID_SIZE * GRID_SIZE;

    GridModel();

    bool isSelected(int row, int col) const;
    void setSelected(int row, int col, bool selected);
    void toggleSelected(int row, int col);
    void reset();

private:
    bool _selected[GRID_SIZE][GRID_SIZE];
};

#endif
