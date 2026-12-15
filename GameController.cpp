#include "GameController.h"

#include <iostream>

GameController::GameController()
    : floorcontroller(floormodel, floorview)
{
}

void GameController::Init()
{
}

void GameController::Update()
{
}

void GameController::Draw()
{
    gameview.Draw(gamemodel, std::cout);
    floorcontroller.ShowCurrentFloor(std::cout);
}