#pragma once

#include "Filters/FilterBase.h"

namespace ip {

class BrightnessFilter final : public FilterBase {
public:
    explicit BrightnessFilter(int offset);

    std::string name() const override;

protected:
    void processRows(
        const ImageBuffer& source,
        ImageBuffer& result,
        int beginRow,
        int endRow) const override;

private:
    int m_offset;
};

} // namespace ip
