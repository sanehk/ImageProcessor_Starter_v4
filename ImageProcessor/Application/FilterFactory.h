#pragma once

#include <memory>
#include <string>

namespace ip {

class FilterBase;

std::unique_ptr<FilterBase> createFilter(const std::string& specification);

} // namespace ip
