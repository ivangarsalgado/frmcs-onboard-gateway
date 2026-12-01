# frmcs-onboard-gateway
FRMCS onboard gateway for train-to-ground communications.

## Build dependencies for FRMCS-OB-GATEWAY C++ project

- **CMake 4.0 or newer.**
- **A C++ compiler and standard library with C++26 support** for the features used by the project. C++26 is the default language mode.
- **Boost** with Program_options and the headers for Asio and DLL.
- **spdlog** for logging from `core` and its plugins.
- **Platform thread support**, detected through CMake's `Threads` package.

