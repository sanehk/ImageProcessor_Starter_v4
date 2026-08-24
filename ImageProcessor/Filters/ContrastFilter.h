#pragma once

#include "Filters/FilterBase.h"

namespace ip {

class ContrastFilter final : public FilterBase {
public:
    explicit ContrastFilter(int percentage);

    std::string name() const override;

protected:
    void processRows(
        const ImageBuffer& source,
        ImageBuffer& result,
        int beginRow,
        int endRow) const override;

private:
    int m_percentage;
};

} // namespace ip
