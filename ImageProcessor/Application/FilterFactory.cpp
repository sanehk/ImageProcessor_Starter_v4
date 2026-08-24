#include "Application/FilterFactory.h"

#include "Core/Exceptions.h"
#include "Filters/BrightnessFilter.h"
#include "Filters/ContrastFilter.h"
#include "Filters/ConvolutionFilter.h"
#include "Filters/FilterBase.h"
#include "Filters/GrayscaleFilter.h"
#include "Filters/HistogramFilter.h"
#include "Filters/ThresholdFilter.h"

#include <charconv>
#include <memory>
#include <string>

namespace ip {

static int parseIntegerParameter(
    const std::string& specification,
    const std::string& prefix,
    int minimum,
    int maximum,
    const std::string& parameterName) {
    if (specification.compare(0, prefix.size(), prefix) != 0) {
        throw FilterError("Unknown filter: " + specification);
    }

    const std::string value = specification.substr(prefix.size());
    int parameter = 0;
    const char* begin = value.data();
    const char* end = begin + value.size();
    const std::from_chars_result parsed = std::from_chars(begin, end, parameter);
    if (value.empty() || parsed.ec != std::errc() || parsed.ptr != end ||
        parameter < minimum || parameter > maximum) {
        throw FilterError(
            parameterName + " must be an integer from " +
            std::to_string(minimum) + " to " + std::to_string(maximum) +
            ": " + specification);
    }
    return parameter;
}

std::unique_ptr<FilterBase> createFilter(const std::string& specification) {
    if (specification == "grayscale") {
        return std::make_unique<GrayscaleFilter>();
    }
    if (specification.compare(0, 11, "brightness:") == 0) {
        return std::make_unique<BrightnessFilter>(parseIntegerParameter(
            specification, "brightness:", -255, 255, "Brightness"));
    }
    if (specification.compare(0, 9, "contrast:") == 0) {
        return std::make_unique<ContrastFilter>(parseIntegerParameter(
            specification, "contrast:", 0, 200, "Contrast"));
    }
    if (specification.compare(0, 10, "threshold:") == 0) {
        return std::make_unique<ThresholdFilter>(parseIntegerParameter(
            specification, "threshold:", 0, 255, "Threshold"));
    }
    if (specification == "blur") {
        return std::make_unique<ConvolutionFilter>(ConvolutionFilter::Mode::Blur);
    }
    if (specification == "sharpen") {
        return std::make_unique<ConvolutionFilter>(ConvolutionFilter::Mode::Sharpen);
    }
    if (specification == "histogram") {
        return std::make_unique<HistogramFilter>();
    }
    throw FilterError("Unknown filter: " + specification);
}

} // namespace ip
