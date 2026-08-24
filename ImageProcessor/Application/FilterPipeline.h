#pragma once

#include <chrono>
#include <string>
#include <vector>

namespace ip {

class ImageBuffer;
struct ProgramOptions;

class FilterPipeline {
public:
    FilterPipeline() = delete;

    static void apply(
        ImageBuffer& image,
        const ProgramOptions& options);

private:
    struct Timing {
        std::string filterName;
        long long microseconds = 0;
    };

    static std::string currentLocalTime();

    static void writeExecutionLog(
        const ProgramOptions& options,
        bool succeeded,
        const std::string& message,
        const std::vector<Timing>& timings,
        long long totalMicroseconds);

    static void writeFailureLogSafely(
        const ProgramOptions& options,
        const std::string& message,
        const std::vector<Timing>& timings,
        long long totalMicroseconds) noexcept;

    static long long elapsedMicroseconds(
        const std::chrono::steady_clock::time_point& start) noexcept;
};

} // namespace ip
