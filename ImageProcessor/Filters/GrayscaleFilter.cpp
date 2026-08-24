#include "Filters/GrayscaleFilter.h"

#include "Core/ImageBuffer.h"
#include "Filters/PixelMath.h"

#include <cstdint>

namespace ip {

std::string GrayscaleFilter::name() const {
    return "grayscale";
}

void GrayscaleFilter::processRows(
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

            // RGB 가중 명도를 계산해 B, G, R 세 채널에 같은 값을 기록한다.
            const std::uint8_t gray =
                calculateLuminance(sourcePixel[0], sourcePixel[1], sourcePixel[2]);
            resultPixel[0] = gray;
            resultPixel[1] = gray;
            resultPixel[2] = gray;
        }
    }
}

} // namespace ip
