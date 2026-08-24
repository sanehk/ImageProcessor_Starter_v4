#include "Model/CircleModel.h"

#include <stdexcept>

bool CircleModel::addPoint(const CirclePoint& point) noexcept {
    if (hasThreePoints()) {
        return false;
    }
    m_points[m_pointCount] = point;
    ++m_pointCount;
    return true;
}

void CircleModel::setPoint(std::size_t index, const CirclePoint& point) {
    if (index >= m_pointCount) {
        throw std::out_of_range("CircleModel point index is out of range");
    }
    m_points[index] = point;
}

void CircleModel::reset() noexcept {
    m_points = {};
    m_pointCount = 0;
}

const CirclePoint& CircleModel::point(std::size_t index) const {
    if (index >= m_pointCount) {
        throw std::out_of_range("CircleModel point index is out of range");
    }
    return m_points[index];
}

int CircleModel::hitTest(const CirclePoint& position) const noexcept {
    const int hitRadius = m_pointRadius + 4;
    const long long hitRadiusSquared =
        static_cast<long long>(hitRadius) * static_cast<long long>(hitRadius);

    for (std::size_t index = 0; index < m_pointCount; ++index) {
        const long long deltaX = static_cast<long long>(position.x) - m_points[index].x;
        const long long deltaY = static_cast<long long>(position.y) - m_points[index].y;
        if (deltaX * deltaX + deltaY * deltaY <= hitRadiusSquared) {
            return static_cast<int>(index);
        }
    }
    return -1;
}
