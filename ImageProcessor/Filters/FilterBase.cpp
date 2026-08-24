#include "Filters/FilterBase.h"
#include "define.h"

#include "Core/ImageBuffer.h"

#include <algorithm>
#include <functional>
#include <thread>
#include <vector>

namespace ip {

static void joinThreads(std::vector<std::thread>& threads) noexcept {
    for (std::thread& thread : threads) {
        if (thread.joinable()) {
            thread.join();
        }
    }
}

void FilterBase::apply(ImageBuffer& image, unsigned int threadCount) const {
    const int totalRows = image.height();
    if (totalRows <= 0) {
        return;
    }

    // 모든 worker는 변경되지 않는 source만 읽고 image를 결과 버퍼로 사용한다.
    // Convolution처럼 주변 픽셀을 참조하는 필터도 처리 순서의 영향을 받지 않는다.
    const ImageBuffer source = image;
    prepare(source);

    const unsigned int workerCount = std::max(
        1U,
        std::min(threadCount, MAX_THREAD_COUNT));

    if (workerCount == 1) {
        processRows(source, image, 0, totalRows);
        finish();
        return;
    }

    std::vector<std::thread> workers;
    workers.reserve(workerCount);

    std::exception_ptr firstException;
    std::mutex exceptionMutex;
    const int baseRows = totalRows / static_cast<int>(workerCount);
    const int extraRows = totalRows % static_cast<int>(workerCount);

    int beginRow = 0;
    try {
        for (unsigned int index = 0; index < workerCount; ++index) {
            const int rowsForWorker =
                baseRows + (index < static_cast<unsigned int>(extraRows) ? 1 : 0);
            const int endRow = beginRow + rowsForWorker;

            workers.emplace_back(
                &FilterBase::processRowsSafely,
                this,
                std::cref(source),
                std::ref(image),
                beginRow,
                endRow,
                std::ref(firstException),
                std::ref(exceptionMutex));

            beginRow = endRow;
        }
    }
    catch (...) {
        joinThreads(workers);
        throw;
    }

    joinThreads(workers);
    if (firstException) {
        std::rethrow_exception(firstException);
    }

    finish();
}

void FilterBase::prepare(const ImageBuffer&) const {
}

void FilterBase::processRowsSafely(
    const ImageBuffer& source,
    ImageBuffer& result,
    int beginRow,
    int endRow,
    std::exception_ptr& firstException,
    std::mutex& exceptionMutex) const noexcept {
    try {
        processRows(source, result, beginRow, endRow);
    }
    catch (...) {
        std::lock_guard<std::mutex> lock(exceptionMutex);
        if (!firstException) {
            firstException = std::current_exception();
        }
    }
}

void FilterBase::finish() const {
}

} // namespace ip
