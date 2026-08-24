#include "Filters/ContrastFilter.h"

#include "Core/Exceptions.h"
#include "Core/ImageBuffer.h"

#include <algorithm>
#include <cstdint>
#include <string>

namespace ip {

ContrastFilter::ContrastFilter(int percentage)
    : m_percentage(percentage) {
    if (percentage < 0 || percentage > 200) {
        throw FilterError("Contrast must be in the range 0 to 200");
    }
}

std::string ContrastFilter::name() const {
    return "contrast:" + std::to_string(m_percentage);
}

void ContrastFilter::processRows(
    const ImageBuffer& source,
    ImageBuffer& result,
    int beginRow,
    int endRow) const {
    for (int y = beginRow; y < endRow; ++y) {
        const std::uint8_t* sourceRow = source.rowPtr(y);
        std::uint8_t* resultRow = result.rowPtr(y);

        for (int x = 0; x < source.width(); ++x) {
            const std::uint8_t* sourcePixel =
                sourceRow + x * ImageBuffer::CHANNELS;
            std::uint8_t* resultPixel =
                resultRow + x * ImageBuffer::CHANNELS;

            // 중간 밝기 128을 기준으로 거리를 확대하거나 축소한다.
            // 100%는 원본, 0%는 모든 채널이 128, 200%는 대비가 두 배가 된다.
            for (int channel = 0; channel < ImageBuffer::CHANNELS; ++channel) {
                const int adjusted =
                    ((static_cast<int>(sourcePixel[channel]) - 128) *
                     m_percentage / 100) + 128;
                resultPixel[channel] = static_cast<std::uint8_t>(
                    std::clamp(adjusted, 0, 255));
            }
        }
    }
}

} // namespace ip
