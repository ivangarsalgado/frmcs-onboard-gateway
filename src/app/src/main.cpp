#include <boost/dll/shared_library.hpp>
#include <boost/program_options.hpp>
#include <boost/asio.hpp>
#include <IApp.hpp>

#include <cstdlib>
#include <exception>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <version.h>

namespace po = boost::program_options;

int main(int argc, char* argv[])
{
    std::string plugin_path;
    po::options_description options{"Allowed options"};
    options.add_options()
        ("help,h", "Show this help message")
        ("version,v", "Version")
        ("plugin,p", po::value<std::string>(&plugin_path)->required(), "Path to the plugin library");

    try {
        po::variables_map arguments;
        po::store(po::parse_command_line(argc, argv, options), arguments);

        if (arguments.count("help")) 
        {
            std::cout << options << '\n';
            return EXIT_SUCCESS;
        }

        if (arguments.count("version"))
        {
            std::cout << FRMCS_VERSION << '\n';
            return EXIT_SUCCESS;
        }

        po::notify(arguments);
    } catch (const po::error& error) {
        std::cerr << error.what() << '\n' << options << '\n';
        return EXIT_FAILURE;
    }

    try {
        std::cout << "Loading plugin '" << plugin_path << "'\n";
        boost::dll::shared_library lib{plugin_path};
        boost::asio::io_context io;

        const auto& create_app = lib.get<CreateApp>("create_app");
        std::unique_ptr<IApp> app{create_app(io)};
        if (!app) {
            throw std::runtime_error{"Plugin factory returned no app"};
        }

        app->run();
        io.run();

    } catch (const std::exception& error) {
        std::cout << "Could not run plugin '" << plugin_path << "': "
                  << error.what() << '\n';
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}
