#pragma once
#include "GameModel.h"
#include "GameView.h"
#include "GameController.h"

class Game
{
public:
    Game();
    void Init();
    void Update();
    void Draw();

private:
    GameController gamecontroller;
};