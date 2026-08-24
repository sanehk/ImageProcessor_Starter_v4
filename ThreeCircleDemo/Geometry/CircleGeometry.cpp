#include "Geometry/CircleGeometry.h"

#include <cmath>

bool calculateCircumcircle(
    const std::array<CirclePoint, CircleModel::POINT_COUNT>& points,
    Circumcircle& result) noexcept {
    const double ax = static_cast<double>(points[0].x);
    const double ay = static_cast<double>(points[0].y);
    const double bx = static_cast<double>(points[1].x);
    const double by = static_cast<double>(points[1].y);
    const double cx = static_cast<double>(points[2].x);
    const double cy = static_cast<double>(points[2].y);

    const double determinant = 2.0 *
        (ax * (by - cy) + bx * (cy - ay) + cx * (ay - by));
    if (std::abs(determinant) < 1.0e-9) {
        result = {};
        return false;
    }

    const double aSquared = ax * ax + ay * ay;
    const double bSquared = bx * bx + by * by;
    const double cSquared = cx * cx + cy * cy;

    result.centerX =
        (aSquared * (by - cy) + bSquared * (cy - ay) + cSquared * (ay - by)) /
        determinant;
    result.centerY =
        (aSquared * (cx - bx) + bSquared * (ax - cx) + cSquared * (bx - ax)) /
        determinant;

    const double deltaX = result.centerX - ax;
    const double deltaY = result.centerY - ay;
    result.radius = std::sqrt(deltaX * deltaX + deltaY * deltaY);

    if (!std::isfinite(result.centerX) ||
        !std::isfinite(result.centerY) ||
        !std::isfinite(result.radius)) {
        result = {};
        return false;
    }
    return true;
}
