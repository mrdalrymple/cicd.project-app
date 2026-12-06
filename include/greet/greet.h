#pragma once

#include <string>

namespace greet {

// Returns "Hello, <name>!".
std::string message(const std::string& name);

// Returns the OS this copy of the library was compiled for ("linux" or "windows").
std::string platform();

}  // namespace greet
