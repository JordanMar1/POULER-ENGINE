#pragma once
#include <exception>

class Error {
    public:
        class ArgFailureException : public std::exception {
            public:
                const char* what() const noexcept override {
                    return "Error: Invalid number of arguments";
                }
        };
        class FlagFailureException : public std::exception {
            public:
                const char* what() const noexcept override {
                    return "Error: Invalid flag inserted";
                }
        };
        class FileFailureException : public std::exception {
            public:
                const char* what() const noexcept override {
                    return "Error: Non Existing file";
                }
        };
        class FileContentFailureException : public std::exception {
            public:
                const char* what() const noexcept override {
                    return "Error: File Content";
                }
        };
};
