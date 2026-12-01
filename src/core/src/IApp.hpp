#pragma once

#include <boost/asio/io_context.hpp>

class IApp
{
    public:
        virtual ~IApp() = default;
        virtual void run() = 0;
};

using CreateApp = IApp*(boost::asio::io_context&);
