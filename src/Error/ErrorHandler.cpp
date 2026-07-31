#include "ErrorHandler.hpp"
#include "Error.hpp"
#include "iostream"

ErrorHandler::ErrorHandler(int argc, char* argv[]) {
    fp = "maps/example.wac";
    db = false;

    if (argc > 3)
        throw Error::ArgFailureException();
    if (argc == 2) {
        std::string arg = argv[1];
        if (arg == "-d" || arg == "--debug")
            db = true;
        else if (arg == "-h" || arg == "--help") {
            std::cout << "Usage: " << argv[0]
                      << " [options]\n\nOptions:\n  -d, --debug   Enable debug mode\n  -h, --help  "
                         "  Show this help message\n";
            exit(0);
        } else {
            fp = argv[1];
        }
    }
    if (argc == 3) {
        std::string arg1 = argv[1];
        std::string arg2 = argv[2];
        if (arg1.compare("-d") == 0 || arg1.compare("--debug") == 0) {
            db = true;
            fp = arg2;
        } else if (arg2.compare("-d") == 0 || arg2.compare("--debug") == 0) {
            db = true;
            fp = arg1;
        } else {
            throw Error::FlagFailureException();
        }
    }
}

ErrorHandler::~ErrorHandler() {
    db = false;
    fp.clear();
}

std::string ErrorHandler::getFilepath() const {
    return fp;
}

bool ErrorHandler::getDebug() const {
    return db;
}
