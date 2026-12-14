#ifndef MyCanvas_h
#define MyCanvas_h

#include "Canvas.h"

class MyCanvas : public Canvas
{
private:
    static const int GRID_SIZE = 20;

    struct GridPoint
    {
        float x;
        float y;
        bool selected;
    };

    GridPoint _grid[GRID_SIZE][GRID_SIZE];

    bool _isDragging;
    bool _hasCircle;

    float _centerX;
    float _centerY;
    float _radius;

    void initializeGrid();
    void updateRadius(int x, int y);
    void selectGridPoints();

public:
    MyCanvas();
    virtual ~MyCanvas();

    void display() override;
    void onKeyboard(unsigned char key, int x, int y) override;
    void onMouseButton(int button, int state, int x, int y) override;
    void onMouseMove(int x, int y) override;
};

#endif