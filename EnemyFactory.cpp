#include "EnemyFactory.h"
#include "Angels.h"
std::unique_ptr<Enemy> CreateEnemy(int id) {
    switch (id) {
    case 0: return std::make_unique<Matriel>();
    case 1: return std::make_unique<Shamshel>();
    case 2: return std::make_unique<Sachiel>();
    case 3: return std::make_unique<Israfel>();
    case 4: return std::make_unique<Bardiel>();
    case 5: return std::make_unique<Ramiel>();
    case 6: return std::make_unique<Leliel>();
    case 7: return std::make_unique<Sahaquiel>();
    case 8: return std::make_unique<Armisael>();
    case 9: return std::make_unique<Zeruel>();
    default: return nullptr;
    }
}

