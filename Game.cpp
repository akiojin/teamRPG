#include "Game.h"

Game::Game()
{
}

void Game::Init()
{
	gamecontroller.Init();
}

void Game::Update()
{
	gamecontroller.Update();
}

void Game::Draw()
{
	gamecontroller.Draw();
}