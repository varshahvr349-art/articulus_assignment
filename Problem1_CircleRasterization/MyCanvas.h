
#ifndef MyCanvas_h
#define MyCanvas_h

#include "Canvas.h"
#include "GridModel.h"

class MyCanvas : public Canvas
{
public:
    MyCanvas();
    virtual ~MyCanvas();

    void display() override;

    void onKeyboard(unsigned char key, int x, int y) override;

    void onMouseButton(int button, int state, int x, int y) override;

    void onMouseMotion(int x, int y) override;

private:
    GridModel _grid;

    int _centerX;
    int _centerY;

    float _radius;

    bool _isDragging;
    bool _hasCircle;

    float _innerRadius;
    float _outerRadius;
};

#endif
