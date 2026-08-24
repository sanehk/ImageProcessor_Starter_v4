#include "Application/CommandLineParser.h"
#include "define.h"

#include "Core/Exceptions.h"

#include <cctype>
#include <charconv>
#include <iostream>
#include <sstream>
#include <string>

namespace ip {

static std::string nextArgument(
    int argc,
    char* argv[],
    int& index,
    const std::string& flag) {
    if (index + 1 >= argc) {
        throw ArgumentError(flag + ": missing value");
    }
    return argv[++index];
}

static std::string trim(const std::string& value) {
    std::size_t first = 0;
    while (first < value.size() &&
           std::isspace(static_cast<unsigned char>(value[first])) != 0) {
        ++first;
    }

    std::size_t last = value.size();
    while (last > first &&
           std::isspace(static_cast<unsigned char>(value[last - 1])) != 0) {
        --last;
    }
    return value.substr(first, last - first);
}

static unsigned int parseThreadCount(const std::string& value) {
    unsigned int result = 0;
    const char* begin = value.data();
    const char* end = begin + value.size();
    const std::from_chars_result parsed = std::from_chars(begin, end, result);
    if (parsed.ec != std::errc() || parsed.ptr != end || result == 0 ||
        result > MAX_THREAD_COUNT) {
        throw ArgumentError(
            "--threads must be an integer from 1 to " +
            std::to_string(MAX_THREAD_COUNT));
    }
    return result;
}

static std::vector<std::string> splitPipeline(const std::string& value) {
    std::vector<std::string> filters;
    std::stringstream stream(value);
    std::string item;
    while (std::getline(stream, item, ',')) {
        item = trim(item);
        if (item.empty()) {
            throw ArgumentError("--pipeline contains an empty filter");
        }
        filters.push_back(item);
    }

    if (filters.empty() || (!value.empty() && value.back() == ',')) {
        throw ArgumentError("--pipeline requires one or more filters");
    }
    return filters;
}

ProgramOptions CommandLineParser::parse(int argc, char* argv[]) {
    ProgramOptions options;

    std::string filterValue;
    std::string pipelineValue;
    bool hasInput = false;
    bool hasOutput = false;
    bool hasFilter = false;
    bool hasPipeline = false;
    bool hasThreads = false;
    bool hasLog = false;

    for (int index = 1; index < argc; ++index) {
        const std::string argument = argv[index];
        if (argument == "--input" || argument == "-i") {
            if (hasInput) {
                throw ArgumentError("--input was specified more than once");
            }
            options.inputPath = nextArgument(argc, argv, index, argument);
            hasInput = true;
        }
        else if (argument == "--output" || argument == "-o") {
            if (hasOutput) {
                throw ArgumentError("--output was specified more than once");
            }
            options.outputPath = nextArgument(argc, argv, index, argument);
            hasOutput = true;
        }
        else if (argument == "--filter" || argument == "-f") {
            if (hasFilter) {
                throw ArgumentError("--filter was specified more than once");
            }
            filterValue = trim(nextArgument(argc, argv, index, argument));
            hasFilter = true;
        }
        else if (argument == "--pipeline") {
            if (hasPipeline) {
                throw ArgumentError("--pipeline was specified more than once");
            }
            pipelineValue = nextArgument(argc, argv, index, argument);
            hasPipeline = true;
        }
        else if (argument == "--threads") {
            if (hasThreads) {
                throw ArgumentError("--threads was specified more than once");
            }
            options.threadCount =
                parseThreadCount(nextArgument(argc, argv, index, argument));
            hasThreads = true;
        }
        else if (argument == "--log") {
            if (hasLog) {
                throw ArgumentError("--log was specified more than once");
            }
            options.logPath = nextArgument(argc, argv, index, argument);
            hasLog = true;
        }
        else {
            throw ArgumentError("Unknown option: " + argument);
        }
    }

    if (!hasInput || options.inputPath.empty()) {
        throw ArgumentError("--input is required");
    }
    if (!hasOutput || options.outputPath.empty()) {
        throw ArgumentError("--output is required");
    }
    if (hasFilter == hasPipeline) {
        throw ArgumentError("Specify exactly one of --filter or --pipeline");
    }
    if (hasFilter) {
        if (filterValue.empty()) {
            throw ArgumentError("--filter requires a non-empty value");
        }
        options.filterSpecs.push_back(filterValue);
    }
    else {
        options.filterSpecs = splitPipeline(pipelineValue);
    }
    if (hasLog && options.logPath.empty()) {
        throw ArgumentError("--log requires a non-empty path");
    }

    return options;
}

void CommandLineParser::printUsage(const std::string& executableName) {
    std::cout
        << "Usage:\n"
        << "  " << executableName
        << " --input <path> --output <path> --filter <name> [options]\n"
        << "  " << executableName
        << " --input <path> --output <path> --pipeline <filters> [options]\n\n"
        << "Required:\n"
        << "  -i, --input <path>       Input 24-bit uncompressed BMP\n"
        << "  -o, --output <path>      Output BMP path\n"
        << "  -f, --filter <name>      Apply one supported filter\n"
        << "      --pipeline <list>    Comma-separated filter chain\n\n"
        << "Filters:\n"
        << "  grayscale                Convert RGB to grayscale\n"
        << "  brightness:<-255-255>    Add a value to every color channel\n"
        << "  contrast:<0-200>         Adjust contrast (100 keeps the original)\n"
        << "  threshold:<0-255>        Convert pixels to black or white\n"
        << "  blur                     Apply a 3x3 box blur\n"
        << "  sharpen                  Apply a 3x3 sharpen kernel\n"
        << "  histogram                Print the luminance distribution\n\n"
        << "Options:\n"
        << "      --threads <1-" << MAX_THREAD_COUNT
        << ">     Worker count (default: 1)\n"
        << "      --log <path>         Append an execution log\n";
}

} // namespace ip
