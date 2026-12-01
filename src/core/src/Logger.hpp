#pragma once

#include <source_location>
#include <string_view>

namespace Logger {

void info(std::string_view message,
          std::source_location location = std::source_location::current());
void error(std::string_view message,
           std::source_location location = std::source_location::current());

}

#define INFO(x) Logger::info(#x)
#define ERROR(x) Logger::error(#x)
