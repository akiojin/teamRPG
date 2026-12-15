#pragma once
#include "GameModel.h"
#include "GameView.h"
#include "FloorModel.h"
#include "FloorView.h"
#include "FloorController.h"

class GameController
{
public:
    GameController();
    void Init();
    void Update();
    void Draw();

private:
    GameModel gamemodel;
    FloorModel floormodel;
    FloorView floorview;
    FloorController floorcontroller;
    GameView gameview;
};