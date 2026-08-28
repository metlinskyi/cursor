#include "hello.hpp"

#include <cstdlib>
#include <iostream>
#include <string>

namespace {

int failures = 0;

void check(bool condition, const char* expression, const char* file, int line) {
    if (condition) {
        return;
    }
    ++failures;
    std::cerr << file << ':' << line << ": FAIL: " << expression << '\n';
}

}  // namespace

#define EXPECT(cond) check(static_cast<bool>(cond), #cond, __FILE__, __LINE__)

int main() {
    const char* platform = platform_name();
    EXPECT(platform != nullptr);
    EXPECT(*platform != '\0');

#if defined(_WIN32)
    EXPECT(std::string(platform) == "Windows");
#elif defined(__APPLE__)
    EXPECT(std::string(platform) == "macOS");
#elif defined(__linux__)
    EXPECT(std::string(platform) == "Linux");
#else
    EXPECT(std::string(platform) == "unknown");
#endif

    const std::string message = greeting();
    EXPECT(message == std::string("Hello, World from ") + platform + "!");
    EXPECT(message.rfind("Hello, World from ", 0) == 0);
    EXPECT(!message.empty() && message.back() == '!');
    EXPECT(message.find(platform) != std::string::npos);

    if (failures != 0) {
        std::cerr << failures << " assertion(s) failed\n";
        return EXIT_FAILURE;
    }

    std::cout << "hello_test: ok (" << platform << ")\n";
    return EXIT_SUCCESS;
}
