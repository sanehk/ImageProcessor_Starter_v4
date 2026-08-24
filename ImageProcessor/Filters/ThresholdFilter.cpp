#include "Filters/ThresholdFilter.h"

#include "Core/Exceptions.h"
#include "Core/ImageBuffer.h"
#include "Filters/PixelMath.h"

#include <cstdint>
#include <string>

namespace ip {

ThresholdFilter::ThresholdFilter(int threshold)
    : m_threshold(static_cast<std::uint8_t>(threshold)) {
    if (threshold < 0 || threshold > 255) {
        throw FilterError("Threshold must be in the range 0 to 255");
    }
}

std::string ThresholdFilter::name() const {
    return "threshold:" + std::to_string(m_threshold);
}

void ThresholdFilter::processRows(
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

            // 명도가 임계값 이상이면 흰색, 미만이면 검은색으로 변환한다.
            const std::uint8_t luminance =
                calculateLuminance(sourcePixel[0], sourcePixel[1], sourcePixel[2]);
            const std::uint8_t value = luminance >= m_threshold ? 255U : 0U;
            resultPixel[0] = value;
            resultPixel[1] = value;
            resultPixel[2] = value;
        }
    }
}

} // namespace ip
