#pragma once

#include <array>
#include <cstddef>

struct CirclePoint {
    int x = 0;
    int y = 0;
};

class CircleModel {
public:
    static constexpr std::size_t POINT_COUNT = 3;

    bool addPoint(const CirclePoint& point) noexcept;
    void setPoint(std::size_t index, const CirclePoint& point);
    void reset() noexcept;

    std::size_t pointCount() const noexcept { return m_pointCount; }
    bool hasThreePoints() const noexcept { return m_pointCount == POINT_COUNT; }
    const CirclePoint& point(std::size_t index) const;
    const std::array<CirclePoint, POINT_COUNT>& points() const noexcept { return m_points; }

    int hitTest(const CirclePoint& position) const noexcept;

    int pointRadius() const noexcept { return m_pointRadius; }
    int outlineThickness() const noexcept { return m_outlineThickness; }
    void setPointRadius(int radius) noexcept { m_pointRadius = radius; }
    void setOutlineThickness(int thickness) noexcept { m_outlineThickness = thickness; }

private:
    std::array<CirclePoint, POINT_COUNT> m_points{};
    std::size_t m_pointCount = 0;
    int m_pointRadius = 10;
    int m_outlineThickness = 2;
};
