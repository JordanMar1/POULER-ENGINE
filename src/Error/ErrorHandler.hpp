#pragma once
#include <string>

class ErrorHandler {
    public:
        ErrorHandler(int argc, char *argv[]);
        ~ErrorHandler();
        std::string getFilepath() const;
        bool getDebug() const;
    private:
        std::string fp;
        bool db;
};
