#pragma once

#include <string>

inline const char* platform_name() {
#if defined(_WIN32)
    return "Windows";
#elif defined(__APPLE__)
    return "macOS";
#elif defined(__linux__)
    return "Linux";
#else
    return "unknown";
#endif
}

inline std::string greeting() {
    return std::string("Hello, World from ") + platform_name() + "!";
}
