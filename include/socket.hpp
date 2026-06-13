#pragma once

#include <iostream>
#include <unistd.h>
class Socket {
    public:
    // Constructor
    explicit Socket(int fd = -1) noexcept : fd_{fd} {}
    // Destructor
    ~Socket() {
        close();
    }

    Socket(const Socket&) = delete; // ban copy constructor
    Socket& operator=(const Socket&) = delete; // ban copy assignment

    Socket(Socket&& other) noexcept: fd_{other.fd_} { // Configure move constructor - socketB{std::move(socketA)}
        other.fd_ = -1;
    }
    Socket& operator=(Socket&& other) { // Configure move assignment operator - socketb = sdt::move(socketA)
        if(this != &other) {
            close();
            fd_ = other.fd_;
            other.fd_ = -1;
        }
        return *this;
    }

    int get() noexcept {
        return fd_;
    }

    bool valid() noexcept {
        return fd_ >= 0;
    }

    void close() noexcept {
        if (fd_ >= 0) {
            ::close(fd_);        
            fd_ = -1;
        } 
    }
    
    private:
    int fd_{-1};
};