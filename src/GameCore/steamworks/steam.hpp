#pragma once

#include <string>

class Steam {
  public:
    bool init();
    void update();
    void shutdown();
    void setStatus(const std::string &st);

  private:
    bool _isPb = false;
};
