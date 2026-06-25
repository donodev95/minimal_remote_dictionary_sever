#include <utils.hpp>
#include <iostream>

void logMessage(std::string_view message) {
    std::cerr << message << std::endl;
} 

void throwSystemError(std::string_view message) {
    throw std::runtime_error(std::string(message) + ": " + std::strerror(errno));
}

int readFull() {
    
    return 0;
}

int writeAll() {
    return 0;
}