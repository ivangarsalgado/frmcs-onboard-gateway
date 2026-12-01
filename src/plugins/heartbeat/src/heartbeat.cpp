#include "heartbeat.h"

#include "Logger.hpp"

#include <boost/config.hpp>
#include <chrono>
#include <source_location>
#include <string>

namespace heartbeat
{
    heartbeat::heartbeat(boost::asio::io_context& io)
    : timer_(io)
    {
    }

    void heartbeat::run()
    {
        const auto location = std::source_location::current();
        timer_.expires_after(std::chrono::seconds{1});
        timer_.async_wait([this, location](const boost::system::error_code& error) {
            if (error) {
                return;
            }

            Logger::info("I'm alive: " + std::to_string(++count_) + "!", location);
            run();
        });
    }
}

extern "C" BOOST_SYMBOL_EXPORT IApp* create_app(boost::asio::io_context& io)
{
    return new heartbeat::heartbeat{io};
}
