#include <Logger.hpp>

#include <memory>
#include <spdlog/sinks/daily_file_sink.h>
#include <spdlog/spdlog.h>

namespace {

spdlog::logger& logger()
{
    static auto instance = [] {
        auto sink = std::make_shared<spdlog::sinks::daily_file_format_sink_mt>(
            SPDLOG_FILENAME_T("logs/%Y-%m-%d_%H-%M-%S.log"), 0, 0);
        spdlog::logger file_logger{"frmcs", sink};
        file_logger.set_pattern("[%H:%M:%S.%e] [%!] [%l] %v");
        file_logger.flush_on(spdlog::level::info);
        return file_logger;
    }();
    return instance;
}

spdlog::source_loc source(std::source_location location)
{
    return {location.file_name(), static_cast<int>(location.line()), location.function_name()};
}

}

namespace Logger 
{

void info(std::string_view message, std::source_location location)
{
    logger().log(source(location), spdlog::level::info, "{}", message);
}

void error(std::string_view message, std::source_location location)
{
    logger().log(source(location), spdlog::level::err, "{}", message);
}

}
