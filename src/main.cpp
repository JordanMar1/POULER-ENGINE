#include "Error/ErrorHandler.hpp"
#include "GameData/GameData.hpp"

int main(int argc, char *argv[])
{
    ErrorHandler e(argc, argv);
    GameData gameData(e.getFilepath());
    return 0;
}
