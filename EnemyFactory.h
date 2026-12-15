#pragma once
#include "Enemy.h"
constexpr int EnemyCount = 10;
// –³Œø‚ÈID‚È‚ç nullptr ‚ğ•Ô‚·B
std::unique_ptr<Enemy> CreateEnemy(int id);

