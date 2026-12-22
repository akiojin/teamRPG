#include "Bench.h"

#include <algorithm>
#include <utility>

#include "Player.h"

bool Bench::Add(std::shared_ptr<Player> player)
{
    if (!player || IsFull())
    {
        return false;
    }
    if (std::find(mMembers.begin(), mMembers.end(), player) != mMembers.end())
    {
        return false;
    }
    mMembers.push_back(std::move(player));
    return true;
}

std::shared_ptr<Player> Bench::Take(std::size_t index)
{
    if (index >= mMembers.size())
    {
        return nullptr;
    }
    std::shared_ptr<Player> player = std::move(mMembers[index]);
    mMembers.erase(mMembers.begin() + index);
    return player;
}

bool Bench::Remove(std::size_t index)
{
    return Take(index) != nullptr;
}
