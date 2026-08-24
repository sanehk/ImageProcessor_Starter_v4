#include "Filters/HistogramFilter.h"

#include "Core/ImageBuffer.h"
#include "Filters/PixelMath.h"

#include <iomanip>
#include <iostream>

namespace ip {

std::string HistogramFilter::name() const {
    return "histogram";
}

void HistogramFilter::prepare(const ImageBuffer&) const {
    m_histogram.fill(0);
}

void HistogramFilter::processRows(
    const ImageBuffer& source,
    ImageBuffer&,
    int beginRow,
    int endRow) const {
    std::array<std::uint64_t, BIN_COUNT> localHistogram{};

    for (int y = beginRow; y < endRow; ++y) {
        const std::uint8_t* sourceRow = source.rowPtr(y);
        for (int x = 0; x < source.width(); ++x) {
            const std::uint8_t* sourcePixel =
                sourceRow + x * ImageBuffer::CHANNELS;
            const std::uint8_t luminance =
                calculateLuminance(sourcePixel[0], sourcePixel[1], sourcePixel[2]);
            ++localHistogram[luminance];
        }
    }

    // 픽셀마다 잠그지 않고 worker별 집계가 끝난 뒤 한 번만 공유 결과에 병합한다.
    std::lock_guard<std::mutex> lock(m_histogramMutex);
    for (std::size_t index = 0; index < BIN_COUNT; ++index) {
        m_histogram[index] += localHistogram[index];
    }
}

void HistogramFilter::finish() const {
    std::cout << "Histogram (luminance 0-255)\n";

    for (std::size_t index = 0; index < BIN_COUNT; ++index) {
        std::cout << std::setw(3) << index << ":"
                  << std::setw(9) << m_histogram[index];
        std::cout << ((index + 1) % 4 == 0 ? '\n' : ' ');
    }
}

} // namespace ip
