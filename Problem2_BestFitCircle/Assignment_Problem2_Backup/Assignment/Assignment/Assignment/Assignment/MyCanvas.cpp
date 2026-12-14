
#include "MyCanvas.h"
#include <iostream>
#include <cmath>
#include <algorithm>

MyCanvas::MyCanvas()
    : _isDragging(false)
    , _hasCircle(false)
    , _centerX(0.0f)
    , _centerY(0.0f)
    , _radius(0.0f)
{
    initializeGrid();

    for (int row = 0; row < GRID_SIZE; ++row)
    {
        for (int col = 0; col < GRID_SIZE; ++col)
        {
            _grid[row][col].selected = false;
        }
    }
}

MyCanvas::~MyCanvas()
{
}

void MyCanvas::initializeGrid()
{
    const float margin = 30.0f;

    float spacingX = (_width - 2.0f * margin) / (GRID_SIZE - 1);
    float spacingY = (_height - 2.0f * margin) / (GRID_SIZE - 1);

    for (int row = 0; row < GRID_SIZE; ++row)
    {
        for (int col = 0; col < GRID_SIZE; ++col)
        {
            _grid[row][col].x = margin + col * spacingX;
            _grid[row][col].y = margin + row * spacingY;
        }
    }
}

void MyCanvas::updateRadius(int x, int y)
{
    float dx = x - _centerX;
    float dy = y - _centerY;

    _radius = std::sqrt(dx * dx + dy * dy);
}

void MyCanvas::selectGridPoints()
{
    float spacingX = (_width - 60.0f) / (GRID_SIZE - 1);
    float spacingY = (_height - 60.0f) / (GRID_SIZE - 1);

    float tolerance = std::min(spacingX, spacingY) / 2.0f;

    bool anySelected = false;

    for (int row = 0; row < GRID_SIZE; ++row)
    {
        for (int col = 0; col < GRID_SIZE; ++col)
        {
            float dx = _grid[row][col].x - _centerX;
            float dy = _grid[row][col].y - _centerY;

            float distance = std::sqrt(dx * dx + dy * dy);
            float difference = std::fabs(distance - _radius);

            _grid[row][col].selected = (difference <= tolerance);

            if (_grid[row][col].selected)
            {
                anySelected = true;
            }
        }
    }

    if (!anySelected)
    {
        float smallestDifference = 1000000.0f;
        int nearestRow = 0;
        int nearestCol = 0;

        for (int row = 0; row < GRID_SIZE; ++row)
        {
            for (int col = 0; col < GRID_SIZE; ++col)
            {
                float dx = _grid[row][col].x - _centerX;
                float dy = _grid[row][col].y - _centerY;

                float distance = std::sqrt(dx * dx + dy * dy);
                float difference = std::fabs(distance - _radius);

                if (difference < smallestDifference)
                {
                    smallestDifference = difference;
                    nearestRow = row;
                    nearestCol = col;
                }
            }
        }

        _grid[nearestRow][nearestCol].selected = true;
    }
}

void MyCanvas::display()
{
    clear();

    // Update grid coordinates without clearing selected points.
    initializeGrid();

    float innerRadius = 1000000.0f;
    float outerRadius = 0.0f;
    bool hasSelectedPoints = false;

    for (int row = 0; row < GRID_SIZE; ++row)
    {
        for (int col = 0; col < GRID_SIZE; ++col)
        {
            if (_grid[row][col].selected)
            {
                drawPoint(
                    static_cast<GLint>(_grid[row][col].x),
                    static_cast<GLint>(_grid[row][col].y),
                    0, 0, 255
                );

                float dx = _grid[row][col].x - _centerX;
                float dy = _grid[row][col].y - _centerY;
                float distance = std::sqrt(dx * dx + dy * dy);

                innerRadius = std::min(innerRadius, distance);
                outerRadius = std::max(outerRadius, distance);

                hasSelectedPoints = true;
            }
            else
            {
                drawPoint(
                    static_cast<GLint>(_grid[row][col].x),
                    static_cast<GLint>(_grid[row][col].y),
                    127, 127, 127
                );
            }
        }
    }

    if (_isDragging || _hasCircle)
    {
        setLineWidth(3.5f);

        drawCircle(
            static_cast<GLint>(_centerX),
            static_cast<GLint>(_centerY),
            static_cast<GLuint>(_radius),
            0, 0, 255
        );

        setLineWidth(1.3f);

        if (_hasCircle && hasSelectedPoints)
        {
            drawCircle(
                static_cast<GLint>(_centerX),
                static_cast<GLint>(_centerY),
                static_cast<GLuint>(innerRadius),
                255, 0, 0
            );

            drawCircle(
                static_cast<GLint>(_centerX),
                static_cast<GLint>(_centerY),
                static_cast<GLuint>(outerRadius),
                255, 0, 0
            );
        }
    }

    swapBuffers();
}

void MyCanvas::onMouseButton(int button, int state, int x, int y)
{
    if (button == GLUT_LEFT_BUTTON)
    {
        if (state == GLUT_DOWN)
        {
            _isDragging = true;
            _hasCircle = false;

            _centerX = static_cast<float>(x);
            _centerY = static_cast<float>(y);
            _radius = 0.0f;

            for (int row = 0; row < GRID_SIZE; ++row)
            {
                for (int col = 0; col < GRID_SIZE; ++col)
                {
                    _grid[row][col].selected = false;
                }
            }
        }
        else if (state == GLUT_UP && _isDragging)
        {
            updateRadius(x, y);

            _isDragging = false;
            _hasCircle = true;

            selectGridPoints();
        }
    }

    refresh();
}

void MyCanvas::onMouseMove(int x, int y)
{
    if (_isDragging)
    {
        updateRadius(x, y);
        refresh();
    }
}

void MyCanvas::onKeyboard(unsigned char key, int x, int y)
{
    if (key == 27)
    {
        exit(0);
    }

    refresh();
}
