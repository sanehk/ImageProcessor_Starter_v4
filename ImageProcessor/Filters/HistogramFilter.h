#pragma once

#include "Filters/FilterBase.h"

#include <array>
#include <cstdint>
#include <mutex>

namespace ip {

class HistogramFilter final : public FilterBase {
public:
    std::string name() const override;

protected:
    void prepare(const ImageBuffer& source) const override;

    void processRows(
        const ImageBuffer& source,
        ImageBuffer& result,
        int beginRow,
        int endRow) const override;

    void finish() const override;

private:
    static constexpr std::size_t BIN_COUNT = 256;

    mutable std::array<std::uint64_t, BIN_COUNT> m_histogram{};
    mutable std::mutex m_histogramMutex;
};

} // namespace ip
