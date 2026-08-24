#pragma once

#include "Application/framework.h"
#include "Model/CircleModel.h"

void drawFilledPoint(
    CDC& deviceContext,
    const CRect& canvas,
    const CirclePoint& center,
    int radius,
    COLORREF color);

void drawCircleOutline(
    CDC& deviceContext,
    const CRect& canvas,
    double centerX,
    double centerY,
    double radius,
    int thickness,
    COLORREF color);
