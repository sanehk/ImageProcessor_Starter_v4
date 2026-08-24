#pragma once

#include <cstdint>

namespace ip {

inline std::uint8_t calculateLuminance(
    std::uint8_t blue,
    std::uint8_t green,
    std::uint8_t red) noexcept {
    // 0.299R + 0.587G + 0.114B를 256 기준 정수 가중치로 근사한다.
    return static_cast<std::uint8_t>(
        (29U * blue + 150U * green + 77U * red + 128U) >> 8U);
}

} // namespace ip
