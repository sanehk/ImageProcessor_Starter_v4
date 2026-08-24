#pragma once

#include "Filters/FilterBase.h"

#include <array>

namespace ip {

class ConvolutionFilter final : public FilterBase {
public:
    enum class Mode {
        Blur,
        Sharpen
    };

    explicit ConvolutionFilter(Mode mode) noexcept;

    std::string name() const override;

protected:
    void processRows(
        const ImageBuffer& source,
        ImageBuffer& result,
        int beginRow,
        int endRow) const override;

private:
    using Kernel = std::array<std::array<int, 3>, 3>;

    static constexpr Kernel BLUR_KERNEL = {{
        {{1, 1, 1}},
        {{1, 1, 1}},
        {{1, 1, 1}}
    }};

    static constexpr Kernel SHARPEN_KERNEL = {{
        {{ 0, -1,  0}},
        {{-1,  5, -1}},
        {{ 0, -1,  0}}
    }};

    const Kernel& kernel() const noexcept;
    int divisor() const noexcept;

    Mode m_mode;
};

} // namespace ip
