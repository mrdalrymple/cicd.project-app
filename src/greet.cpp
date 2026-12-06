#include "greet/greet.h"

namespace greet {

std::string message(const std::string& name) {
    return "Hello, " + name + "!";
}

std::string platform() {
#if defined(_WIN32)
    return "windows";
#elif defined(__linux__)
    return "linux";
#else
    return "unknown";
#endif
}

}  // namespace greet
