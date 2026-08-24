#include "Filters/ConvolutionFilter.h"

#include "Core/ImageBuffer.h"

#include <algorithm>
#include <cstdint>

namespace ip {

ConvolutionFilter::ConvolutionFilter(Mode mode) noexcept
    : m_mode(mode) {
}

std::string ConvolutionFilter::name() const {
    return m_mode == Mode::Blur ? "blur" : "sharpen";
}

const ConvolutionFilter::Kernel& ConvolutionFilter::kernel() const noexcept {
    return m_mode == Mode::Blur ? BLUR_KERNEL : SHARPEN_KERNEL;
}

int ConvolutionFilter::divisor() const noexcept {
    return m_mode == Mode::Blur ? 9 : 1;
}

void ConvolutionFilter::processRows(
    const ImageBuffer& source,
    ImageBuffer& result,
    int beginRow,
    int endRow) const {
    if (source.width() < 3 || source.height() < 3) {
        return;
    }

    const Kernel& selectedKernel = kernel();
    const int selectedDivisor = divisor();

    // 3x3 이웃이 완성되는 내부 픽셀만 계산한다.
    // result는 원본 이미지로 시작하므로 가장자리 한 줄은 원본 그대로 유지된다.
    const int firstRow = std::max(beginRow, 1);
    const int lastRow = std::min(endRow, source.height() - 1);

    for (int y = firstRow; y < lastRow; ++y) {
        std::uint8_t* resultRow = result.rowPtr(y);

        for (int x = 1; x < source.width() - 1; ++x) {
            std::uint8_t* resultPixel =
                resultRow + x * ImageBuffer::CHANNELS;

            for (int channel = 0; channel < ImageBuffer::CHANNELS; ++channel) {
                int weightedSum = 0;

                // source만 읽기 때문에 앞에서 계산한 결과가 다음 픽셀에 섞이지 않는다.
                for (int kernelY = 0; kernelY < 3; ++kernelY) {
                    const std::uint8_t* sourceRow =
                        source.rowPtr(y + kernelY - 1);
                    for (int kernelX = 0; kernelX < 3; ++kernelX) {
                        const std::uint8_t* sourcePixel =
                            sourceRow +
                            (x + kernelX - 1) * ImageBuffer::CHANNELS;
                        weightedSum +=
                            sourcePixel[channel] * selectedKernel[kernelY][kernelX];
                    }
                }

                const int adjusted = weightedSum / selectedDivisor;
                resultPixel[channel] = static_cast<std::uint8_t>(
                    std::clamp(adjusted, 0, 255));
            }
        }
    }
}

} // namespace ip
