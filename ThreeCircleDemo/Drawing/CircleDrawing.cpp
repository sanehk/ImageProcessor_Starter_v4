#include "Drawing/CircleDrawing.h"

#include <algorithm>
#include <cmath>

namespace {

void putPixel(
    CDC& deviceContext,
    const CRect& canvas,
    int localX,
    int localY,
    COLORREF color) {
    if (localX < 0 || localY < 0 ||
        localX >= canvas.Width() || localY >= canvas.Height()) {
        return;
    }
    deviceContext.SetPixelV(canvas.left + localX, canvas.top + localY, color);
}

} // namespace

void drawFilledPoint(
    CDC& deviceContext,
    const CRect& canvas,
    const CirclePoint& center,
    int radius,
    COLORREF color) {
    const long long radiusSquared =
        static_cast<long long>(radius) * static_cast<long long>(radius);
    for (int y = -radius; y <= radius; ++y) {
        const long long ySquared = static_cast<long long>(y) * y;
        const int span = static_cast<int>(
            std::sqrt(static_cast<double>(radiusSquared - ySquared)));
        for (int x = -span; x <= span; ++x) {
            putPixel(deviceContext, canvas, center.x + x, center.y + y, color);
        }
    }
}

void drawCircleOutline(
    CDC& deviceContext,
    const CRect& canvas,
    double centerX,
    double centerY,
    double radius,
    int thickness,
    COLORREF color) {
    const double innerRadius = std::max(0.0, radius - (thickness - 1) / 2.0);
    const double outerRadius = radius + thickness / 2.0;
    const double innerSquared = innerRadius * innerRadius;
    const double outerSquared = outerRadius * outerRadius;

    const double lastX = static_cast<double>(canvas.Width() - 1);
    const double lastY = static_cast<double>(canvas.Height() - 1);
    const double unclippedLeft = centerX - outerRadius;
    const double unclippedRight = centerX + outerRadius;
    const double unclippedTop = centerY - outerRadius;
    const double unclippedBottom = centerY + outerRadius;
    if (unclippedRight < 0.0 || unclippedBottom < 0.0 ||
        unclippedLeft > lastX || unclippedTop > lastY) {
        return;
    }

    const int left = static_cast<int>(std::floor(std::max(0.0, unclippedLeft)));
    const int right = static_cast<int>(std::ceil(std::min(lastX, unclippedRight)));
    const int top = static_cast<int>(std::floor(std::max(0.0, unclippedTop)));
    const int bottom = static_cast<int>(std::ceil(std::min(lastY, unclippedBottom)));

    for (int y = top; y <= bottom; ++y) {
        const double deltaY = static_cast<double>(y) - centerY;
        for (int x = left; x <= right; ++x) {
            const double deltaX = static_cast<double>(x) - centerX;
            const double distanceSquared = deltaX * deltaX + deltaY * deltaY;
            if (distanceSquared >= innerSquared && distanceSquared <= outerSquared) {
                putPixel(deviceContext, canvas, x, y, color);
            }
        }
    }
}
