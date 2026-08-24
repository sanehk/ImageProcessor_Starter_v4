#pragma once

#include "Filters/FilterBase.h"

#include <cstdint>

namespace ip {

class ThresholdFilter final : public FilterBase {
public:
    explicit ThresholdFilter(int threshold);

    std::string name() const override;

protected:
    void processRows(
        const ImageBuffer& source,
        ImageBuffer& result,
        int beginRow,
        int endRow) const override;

private:
    std::uint8_t m_threshold;
};

} // namespace ip
