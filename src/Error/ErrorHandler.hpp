#pragma once
#include <string>

class ErrorHandler {
  public:
    ErrorHandler(int argc, char* argv[]);
    ~ErrorHandler();
    const std::string getFilepath() const;
    bool getDebug() const;

  private:
    std::string _fp = "maps/example.wac";
    bool db;
};
