#pragma once

#include <string>

class Steam {
    public:
        bool init();
        void update();
        void shutdown();
        void setStatus(std::string st);
    private:
        bool _isPb = false;
};
