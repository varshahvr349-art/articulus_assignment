
#ifndef GEOMETRY_UTILS_H
#define GEOMETRY_UTILS_H

#include <cmath>

namespace GeometryUtils
{
    double distance(
        double x1, double y1,
        double x2, double y2
    );

    bool isFinite(double value);
}

#endif
