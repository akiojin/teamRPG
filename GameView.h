#pragma once

#include <iosfwd>

#include "GameModel.h"

class GameView
{
public:
    void Draw(const GameModel& model, std::ostream& output) const;
    void DrawShop(const GameModel& model, std::ostream& output) const;
};