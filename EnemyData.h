#pragma once

#include <string>

struct EnemyData {
    int id = 0;
    std::string name;

    int hp = 1;
    int mp = 0;
    int attack = 0;
    int defense = 0;
    int speed = 0;
    int criticalRate = 0; // 0`100%

    int gold = 0;
    int exp = 0;
};