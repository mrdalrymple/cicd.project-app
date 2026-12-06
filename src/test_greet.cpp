#include <cstdlib>
#include <iostream>

#include "greet/greet.h"

static int failures = 0;

static void expect(bool ok, const char* what) {
    if (!ok) {
        std::cerr << "FAIL: " << what << "\n";
        ++failures;
    }
}

int main() {
    expect(greet::message("CI") == "Hello, CI!", "message formats the name");
    const std::string os = greet::platform();
    expect(os == "linux" || os == "windows", "platform is a known OS");
    if (failures != 0) {
        return EXIT_FAILURE;
    }
    std::cout << "greet tests passed on " << os << "\n";
    return EXIT_SUCCESS;
}
