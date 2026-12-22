#include "Game.h"

#include <exception>
#include <iostream>

int main()
{
    try
    {
        Game game;
        game.Init();
        game.Update();
        return 0;
    }
    catch (const std::exception& error)
    {
        std::cerr << error.what() << '\n';
        return 1;
    }
}