#pragma once

#include <IApp.hpp>

#include <boost/asio/steady_timer.hpp>
#include <cstdint>

namespace heartbeat
{
    class heartbeat : public IApp
    {
        public: 
            explicit heartbeat(boost::asio::io_context& io);

            void run() override;
        
        private:
            boost::asio::steady_timer timer_;
            std::uint64_t count_ = 0;
    };
}

