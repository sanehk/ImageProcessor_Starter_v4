#include "Application/FilterPipeline.h"

#include "Application/CommandLineParser.h"
#include "Application/FilterFactory.h"
#include "Core/ImageBuffer.h"
#include "Filters/FilterBase.h"

#include <ctime>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <memory>
#include <sstream>
#include <stdexcept>

namespace ip {

std::string FilterPipeline::currentLocalTime() {
    const std::time_t now = std::time(nullptr);
    std::tm localTime{};
    localtime_s(&localTime, &now);

    std::ostringstream result;
    result << std::put_time(&localTime, "%Y-%m-%d %H:%M:%S");
    return result.str();
}

void FilterPipeline::writeExecutionLog(
    const ProgramOptions& options,
    bool succeeded,
    const std::string& message,
    const std::vector<Timing>& timings,
    long long totalMicroseconds) {
    if (options.logPath.empty()) {
        return;
    }

    std::ofstream log(options.logPath, std::ios::app);
    if (!log) {
        throw std::runtime_error("Cannot open log file: " + options.logPath);
    }

    log << "[" << currentLocalTime() << "] " << (succeeded ? "SUCCESS" : "FAILURE") << '\n'
        << "  input=" << options.inputPath << '\n'
        << "  output=" << options.outputPath << '\n'
        << "  threads=" << options.threadCount << '\n';
    for (const Timing& timing : timings) {
        log << "  filter=" << timing.filterName
            << " elapsed_us=" << timing.microseconds << '\n';
    }
    log << "  total_us=" << totalMicroseconds << '\n';
    if (!message.empty()) {
        log << "  message=" << message << '\n';
    }
    log << '\n';

    if (!log) {
        throw std::runtime_error("Failed to write log file: " + options.logPath);
    }
}

void FilterPipeline::writeFailureLogSafely(
    const ProgramOptions& options,
    const std::string& message,
    const std::vector<Timing>& timings,
    long long totalMicroseconds) noexcept {
    try {
        writeExecutionLog(options, false, message, timings, totalMicroseconds);
    }
    catch (const std::exception& logError) {
        std::cerr << "[Log] " << logError.what() << '\n';
    }
}

long long FilterPipeline::elapsedMicroseconds(
    const std::chrono::steady_clock::time_point& start) noexcept {
    return std::chrono::duration_cast<std::chrono::microseconds>(
        std::chrono::steady_clock::now() - start).count();
}

void FilterPipeline::apply(
    ImageBuffer& image,
    const ProgramOptions& options) {
    const std::chrono::steady_clock::time_point totalStart =
        std::chrono::steady_clock::now();
    std::vector<Timing> timings;

    try {
        std::vector<std::unique_ptr<FilterBase>> filters;
        filters.reserve(options.filterSpecs.size());
        for (const std::string& specification : options.filterSpecs) {
            filters.push_back(createFilter(specification));
        }

        // 파이프라인은 앞 필터의 결과를 다음 필터의 입력으로 사용하므로
        // 필터끼리는 병렬 실행하지 않고 CLI에 지정된 순서대로 적용한다.
        for (const std::unique_ptr<FilterBase>& filter : filters) {
            const std::chrono::steady_clock::time_point filterStart =
                std::chrono::steady_clock::now();
            filter->apply(image, options.threadCount);

            Timing timing;
            timing.filterName = filter->name();
            timing.microseconds = elapsedMicroseconds(filterStart);
            timings.push_back(timing);
            std::cout << "Applied: " << timing.filterName
                      << " (" << timing.microseconds << " us)\n";
        }

        const long long total = elapsedMicroseconds(totalStart);
        writeExecutionLog(options, true, std::string(), timings, total);
    }
    catch (const std::exception& error) {
        const long long total = elapsedMicroseconds(totalStart);
        writeFailureLogSafely(options, error.what(), timings, total);
        throw;
    }
    catch (...) {
        const long long total = elapsedMicroseconds(totalStart);
        writeFailureLogSafely(options, "Unknown error", timings, total);
        throw;
    }
}

} // namespace ip
