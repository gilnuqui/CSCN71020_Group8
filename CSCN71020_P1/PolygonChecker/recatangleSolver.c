/*
#include <math.h>
#include "rectanglesolver.h"

int analyzeFourSides(float x1, float y1,
    float x2, float y2,
    float x3, float y3,
    float x4, float y4,
    double* perimeter, double* area)
{
    double side1 = sqrt(pow(x2 - x1, 2) + pow(y2 - y1, 2));
    double side2 = sqrt(pow(x3 - x2, 2) + pow(y3 - y2, 2));
    double side3 = sqrt(pow(x4 - x3, 2) + pow(y4 - y3, 2));
    double side4 = sqrt(pow(x1 - x4, 2) + pow(y1 - y4, 2));

    *perimeter = side1 + side2 + side3 + side4;

    *area = fabs(
        x1 * y2 + x2 * y3 + x3 * y4 + x4 * y1
        - y1 * x2 - y2 * x3 - y3 * x4 - y4 * x1
    ) / 2.0;

    if (*area == 0)
        return 0;

    return 1;
}
*/


#include <math.h>
#include "rectanglesolver.h"

#define EPSILON 0.000001

int analyzeFourSides(float x1, float y1,
    float x2, float y2,
    float x3, float y3,
    float x4, float y4,
    double* perimeter, double* area)
{
    double side1 = sqrt(pow(x2 - x1, 2) + pow(y2 - y1, 2));
    double side2 = sqrt(pow(x3 - x2, 2) + pow(y3 - y2, 2));
    double side3 = sqrt(pow(x4 - x3, 2) + pow(y4 - y3, 2));
    double side4 = sqrt(pow(x1 - x4, 2) + pow(y1 - y4, 2));

    *perimeter = side1 + side2 + side3 + side4;

    *area = fabs(
        x1 * y2 + x2 * y3 + x3 * y4 + x4 * y1
        - y1 * x2 - y2 * x3 - y3 * x4 - y4 * x1
    ) / 2.0;

    // a zero-length side means duplicate points
    if (side1 < EPSILON || side2 < EPSILON ||
        side3 < EPSILON || side4 < EPSILON)
        return 0;

    // dot product of each pair of adjacent sides (0 means 90 degrees)
    double d1 = (x2 - x1) * (x3 - x2) + (y2 - y1) * (y3 - y2);
    double d2 = (x3 - x2) * (x4 - x3) + (y3 - y2) * (y4 - y3);
    double d3 = (x4 - x3) * (x1 - x4) + (y4 - y3) * (y1 - y4);
    double d4 = (x1 - x4) * (x2 - x1) + (y1 - y4) * (y2 - y1);

    if (fabs(d1) < EPSILON && fabs(d2) < EPSILON &&
        fabs(d3) < EPSILON && fabs(d4) < EPSILON)
        return 1;

    return 0;
}