#pragma once

#include "Model/CircleModel.h"

#include <array>

struct Circumcircle {
    double centerX = 0.0;
    double centerY = 0.0;
    double radius = 0.0;
};

bool calculateCircumcircle(
    const std::array<CirclePoint, CircleModel::POINT_COUNT>& points,
    Circumcircle& result) noexcept;
