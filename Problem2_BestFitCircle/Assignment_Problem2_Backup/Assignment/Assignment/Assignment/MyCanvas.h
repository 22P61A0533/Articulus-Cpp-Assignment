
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

    // Best-fit circle
    bool _hasFitCircle;
    float _fitCenterX;
    float _fitCenterY;
    float _fitRadius;

    // Best-fit ellipse
    bool _hasFitEllipse;
    float _ellipseCenterX;
    float _ellipseCenterY;
    float _ellipseRadiusX;
    float _ellipseRadiusY;
    float _ellipseAngle;

    void initializeGrid();

    void findNearestGridPoint(
        int x, int y, int& row, int& col);

    void calculateBestFitCircle();
    void calculateBestFitEllipse();

public:
    MyCanvas();
    virtual ~MyCanvas();

    void display() override;

    void onKeyboard(
        unsigned char key, int x, int y) override;

    void onMouseButton(
        int button, int state, int x, int y) override;

    void onMouseMove(int x, int y) override;
};

#endif // MyCanvas_h
