#pragma once

#include "Filters/FilterBase.h"

namespace ip {

class GrayscaleFilter final : public FilterBase {
public:
    std::string name() const override;

protected:
    void processRows(
        const ImageBuffer& source,
        ImageBuffer& result,
        int beginRow,
        int endRow) const override;
};

} // namespace ip
