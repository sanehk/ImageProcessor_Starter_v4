#pragma once

#include <string>
#include <vector>

namespace ip {

struct ProgramOptions {
    std::string inputPath;
    std::string outputPath;
    std::vector<std::string> filterSpecs;
    std::string logPath;
    unsigned int threadCount = 1;
};

class CommandLineParser {
public:
    CommandLineParser() = delete;

    static ProgramOptions parse(int argc, char* argv[]);
    static void printUsage(const std::string& executableName);
};

} // namespace ip
