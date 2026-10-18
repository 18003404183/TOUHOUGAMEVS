#include "Core/Game.h"

#ifdef _WIN32
#include <Windows.h>
#endif

int main(int argc, char* argv[])
{
#ifdef _WIN32
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
#endif

    Game game;
    if (!game.init_game())
    {
        return 0;
    }

    game.start();
    game.end();

    return 0;
}

