#include "Filters/BrightnessFilter.h"

#include "Core/Exceptions.h"
#include "Core/ImageBuffer.h"

#include <algorithm>
#include <cstdint>
#include <string>

namespace ip {

BrightnessFilter::BrightnessFilter(int offset)
    : m_offset(offset) {
    if (offset < -255 || offset > 255) {
        throw FilterError("Brightness must be in the range -255 to 255");
    }
}

std::string BrightnessFilter::name() const {
    return "brightness:" + std::to_string(m_offset);
}

void BrightnessFilter::processRows(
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

            // 밝기 보정값을 각 채널에 더하고 BMP 채널 범위인 0~255로 제한한다.
            for (int channel = 0; channel < ImageBuffer::CHANNELS; ++channel) {
                const int adjusted = sourcePixel[channel] + m_offset;
                resultPixel[channel] = static_cast<std::uint8_t>(
                    std::clamp(adjusted, 0, 255));
            }
        }
    }
}

} // namespace ip
