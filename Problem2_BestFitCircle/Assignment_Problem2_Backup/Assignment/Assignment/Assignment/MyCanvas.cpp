
#include "MyCanvas.h"
#include <cmath>
#include <algorithm>
#include <cstdlib>

MyCanvas::MyCanvas()
    : _hasFitCircle(false)
    , _fitCenterX(0.0f)
    , _fitCenterY(0.0f)
    , _fitRadius(0.0f)
    , _hasFitEllipse(false)
    , _ellipseCenterX(0.0f)
    , _ellipseCenterY(0.0f)
    , _ellipseRadiusX(0.0f)
    , _ellipseRadiusY(0.0f)
    , _ellipseAngle(0.0f)
{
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

void MyCanvas::findNearestGridPoint(
    int x, int y, int& nearestRow, int& nearestCol)
{
    float smallestDistance = 1000000.0f;

    nearestRow = -1;
    nearestCol = -1;

    for (int row = 0; row < GRID_SIZE; ++row)
    {
        for (int col = 0; col < GRID_SIZE; ++col)
        {
            float dx = _grid[row][col].x - x;
            float dy = _grid[row][col].y - y;

            float distance = std::sqrt(dx * dx + dy * dy);

            if (distance < smallestDistance)
            {
                smallestDistance = distance;
                nearestRow = row;
                nearestCol = col;
            }
        }
    }

    float spacing = std::min(
        (_width - 60.0f) / (GRID_SIZE - 1),
        (_height - 60.0f) / (GRID_SIZE - 1)
    );

    if (smallestDistance > spacing / 2.0f)
    {
        nearestRow = -1;
        nearestCol = -1;
    }
}

void MyCanvas::calculateBestFitCircle()
{
    int count = 0;

    double sumX = 0.0;
    double sumY = 0.0;
    double sumXX = 0.0;
    double sumYY = 0.0;
    double sumXY = 0.0;
    double sumXXX = 0.0;
    double sumYYY = 0.0;
    double sumXXY = 0.0;
    double sumXYY = 0.0;

    for (int row = 0; row < GRID_SIZE; ++row)
    {
        for (int col = 0; col < GRID_SIZE; ++col)
        {
            if (_grid[row][col].selected)
            {
                double x = _grid[row][col].x;
                double y = _grid[row][col].y;

                double xx = x * x;
                double yy = y * y;

                sumX += x;
                sumY += y;
                sumXX += xx;
                sumYY += yy;
                sumXY += x * y;
                sumXXX += xx * x;
                sumYYY += yy * y;
                sumXXY += xx * y;
                sumXYY += x * yy;

                ++count;
            }
        }
    }

    if (count < 3)
    {
        _hasFitCircle = false;
        return;
    }

    double matrix[3][4] =
    {
        { sumXX, sumXY, sumX, -(sumXXX + sumXYY) },
        { sumXY, sumYY, sumY, -(sumXXY + sumYYY) },
        { sumX, sumY, static_cast<double>(count),
          -(sumXX + sumYY) }
    };

    // Gaussian elimination
    for (int i = 0; i < 3; ++i)
    {
        int pivot = i;

        for (int j = i + 1; j < 3; ++j)
        {
            if (std::fabs(matrix[j][i]) >
                std::fabs(matrix[pivot][i]))
            {
                pivot = j;
            }
        }

        if (std::fabs(matrix[pivot][i]) < 1e-10)
        {
            _hasFitCircle = false;
            return;
        }

        for (int k = 0; k < 4; ++k)
        {
            std::swap(matrix[i][k], matrix[pivot][k]);
        }

        double divisor = matrix[i][i];

        for (int k = i; k < 4; ++k)
        {
            matrix[i][k] /= divisor;
        }

        for (int j = 0; j < 3; ++j)
        {
            if (j != i)
            {
                double factor = matrix[j][i];

                for (int k = i; k < 4; ++k)
                {
                    matrix[j][k] -= factor * matrix[i][k];
                }
            }
        }
    }

    double A = matrix[0][3];
    double B = matrix[1][3];
    double C = matrix[2][3];

    double centerX = -A / 2.0;
    double centerY = -B / 2.0;

    double radiusSquared =
        centerX * centerX + centerY * centerY - C;

    if (radiusSquared <= 0.0)
    {
        _hasFitCircle = false;
        return;
    }

    _fitCenterX = static_cast<float>(centerX);
    _fitCenterY = static_cast<float>(centerY);
    _fitRadius = static_cast<float>(std::sqrt(radiusSquared));

    _hasFitCircle = true;
}

void MyCanvas::calculateBestFitEllipse()
{
    int count = 0;

    // We fit the equation:
    // A*x*x + B*x*y + C*y*y + D*x + E*y = 1

    double matrix[5][6] = {};

    for (int row = 0; row < GRID_SIZE; ++row)
    {
        for (int col = 0; col < GRID_SIZE; ++col)
        {
            if (!_grid[row][col].selected)
                continue;

            double x = _grid[row][col].x;
            double y = _grid[row][col].y;

            double values[5] =
            {
                x * x,
                x * y,
                y * y,
                x,
                y
            };

            // Build the least-squares normal equations.
            for (int i = 0; i < 5; ++i)
            {
                for (int j = 0; j < 5; ++j)
                {
                    matrix[i][j] += values[i] * values[j];
                }

                matrix[i][5] += values[i];
            }

            ++count;
        }
    }

    if (count < 5)
    {
        _hasFitEllipse = false;
        return;
    }

    // Solve the 5x5 system using Gaussian elimination.
    for (int i = 0; i < 5; ++i)
    {
        int pivot = i;

        for (int j = i + 1; j < 5; ++j)
        {
            if (std::fabs(matrix[j][i]) >
                std::fabs(matrix[pivot][i]))
            {
                pivot = j;
            }
        }

        if (std::fabs(matrix[pivot][i]) < 1e-10)
        {
            _hasFitEllipse = false;
            return;
        }

        for (int k = 0; k < 6; ++k)
        {
            std::swap(matrix[i][k], matrix[pivot][k]);
        }

        double divisor = matrix[i][i];

        for (int k = i; k < 6; ++k)
        {
            matrix[i][k] /= divisor;
        }

        for (int j = 0; j < 5; ++j)
        {
            if (j == i)
                continue;

            double factor = matrix[j][i];

            for (int k = i; k < 6; ++k)
            {
                matrix[j][k] -= factor * matrix[i][k];
            }
        }
    }

    double A = matrix[0][5];
    double B = matrix[1][5];
    double C = matrix[2][5];
    double D = matrix[3][5];
    double E = matrix[4][5];

    // The quadratic part of the equation is:
    // A*x*x + B*x*y + C*y*y

    double determinant = 4.0 * A * C - B * B;

    if (std::fabs(determinant) < 1e-10)
    {
        _hasFitEllipse = false;
        return;
    }

    // Calculate the ellipse center.
    double centerX = (B * E - 2.0 * C * D) / determinant;
    double centerY = (B * D - 2.0 * A * E) / determinant;

    // Evaluate the equation at the center.
    double centerValue =
        A * centerX * centerX +
        B * centerX * centerY +
        C * centerY * centerY +
        D * centerX +
        E * centerY;

    double scale = 1.0 - centerValue;

    // Calculate the eigenvalues of the quadratic matrix.
    double discriminant = std::sqrt(
        (A - C) * (A - C) + B * B
    );

    double eigenvalue1 =
        (A + C + discriminant) / 2.0;

    double eigenvalue2 =
        (A + C - discriminant) / 2.0;

    // A valid ellipse requires both eigenvalues
    // and the translated scale to have matching signs.
    if (eigenvalue1 * eigenvalue2 <= 0.0 ||
        scale * eigenvalue1 <= 0.0 ||
        scale * eigenvalue2 <= 0.0)
    {
        _hasFitEllipse = false;
        return;
    }

    double radius1Squared = scale / eigenvalue1;
    double radius2Squared = scale / eigenvalue2;

    if (radius1Squared <= 0.0 || radius2Squared <= 0.0)
    {
        _hasFitEllipse = false;
        return;
    }

    // Calculate the ellipse orientation.
    double angle = 0.5 * std::atan2(B, A - C);

    _ellipseCenterX = static_cast<float>(centerX);
    _ellipseCenterY = static_cast<float>(centerY);

    _ellipseRadiusX = static_cast<float>(
        std::sqrt(radius1Squared)
        );

    _ellipseRadiusY = static_cast<float>(
        std::sqrt(radius2Squared)
        );

    _ellipseAngle = static_cast<float>(angle);

    _hasFitEllipse = true;
}

void MyCanvas::display()
{
    clear();

    initializeGrid();

    // Draw all grid points.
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

    // Draw the best-fit circle in red.
    if (_hasFitCircle)
    {
        setLineWidth(2.5f);

        drawCircle(
            static_cast<GLint>(_fitCenterX),
            static_cast<GLint>(_fitCenterY),
            static_cast<GLuint>(_fitRadius),
            255, 0, 0
        );
    }

    // Draw the best-fit ellipse in green.
    if (_hasFitEllipse)
    {
        const int segments = 100;
        const double pi = std::acos(-1.0);

        double cosAngle = std::cos(_ellipseAngle);
        double sinAngle = std::sin(_ellipseAngle);

        glColor3ub(0, 180, 0);
        glLineWidth(2.5f);

        glBegin(GL_LINE_LOOP);

        for (int i = 0; i < segments; ++i)
        {
            double angle = 2.0 * pi * i / segments;

            double localX = _ellipseRadiusX * std::cos(angle);
            double localY = _ellipseRadiusY * std::sin(angle);

            double x =
                _ellipseCenterX +
                localX * cosAngle -
                localY * sinAngle;

            double y =
                _ellipseCenterY +
                localX * sinAngle +
                localY * cosAngle;

            glVertex2f(
                static_cast<GLfloat>(x),
                static_cast<GLfloat>(_height - y)
            );
        }

        glEnd();
    }

    setLineWidth(1.3f);

    swapBuffers();
}

void MyCanvas::onMouseButton(
    int button, int state, int x, int y)
{
    if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN)
    {
        int row;
        int col;

        findNearestGridPoint(x, y, row, col);

        if (row != -1 && col != -1)
        {
            _grid[row][col].selected =
                !_grid[row][col].selected;

            _hasFitCircle = false;
            _hasFitEllipse = false;
        }
    }

    refresh();
}

void MyCanvas::onMouseMove(int x, int y)
{
    // No dragging action is required in Problem 2.
}

void MyCanvas::onKeyboard(
    unsigned char key, int x, int y)
{
    if (key == 27)
    {
        exit(0);
    }
    else if (key == 'g' || key == 'G')
    {
        calculateBestFitCircle();
        _hasFitEllipse = false;
    }
    else if (key == 'e' || key == 'E')
    {
        calculateBestFitEllipse();
        _hasFitCircle = false;
    }
    else if (key == 'c' || key == 'C')
    {
        for (int row = 0; row < GRID_SIZE; ++row)
        {
            for (int col = 0; col < GRID_SIZE; ++col)
            {
                _grid[row][col].selected = false;
            }
        }

        _hasFitCircle = false;
        _hasFitEllipse = false;
    }

    refresh();
}
