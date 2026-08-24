#pragma once

#include <exception>
#include <mutex>
#include <string>

namespace ip {

class ImageBuffer;

class FilterBase {
public:
    virtual ~FilterBase() = default;

    virtual std::string name() const = 0;
    void apply(ImageBuffer& image, unsigned int threadCount) const;

protected:
    virtual void prepare(const ImageBuffer& source) const;

    virtual void processRows(
        const ImageBuffer& source,
        ImageBuffer& result,
        int beginRow,
        int endRow) const = 0;

    virtual void finish() const;

private:
    void processRowsSafely(
        const ImageBuffer& source,
        ImageBuffer& result,
        int beginRow,
        int endRow,
        std::exception_ptr& firstException,
        std::mutex& exceptionMutex) const noexcept;
};

} // namespace ip
