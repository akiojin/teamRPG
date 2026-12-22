#include "Party.h"

#include <algorithm>
#include <utility>

namespace
{
    bool MovePlayer(Party::PlayerList& from, std::size_t index, Party::PlayerList& to)
    {
        if (index >= from.size() || !from[index])
            return false;

        // 同じIDの別個体は移動できる。同一の実体は重複させない。
        if (std::count(from.begin(), from.end(), from[index]) != 1 ||
            std::find(to.begin(), to.end(), from[index]) != to.end())
            return false;

        to.push_back(std::move(from[index]));
        from.erase(from.begin() + index);
        return true;
    }
}

std::size_t Party::GetDeployLimit(int floor)
{
    if (floor < 1) return 0;
    if (floor == 1) return 2;
    if (floor == 2) return 3;
    return 4;
}

bool Party::IsFull(int floor) const
{
    return mMembers.size() >= GetDeployLimit(floor);
}

bool Party::DeployFromBench(Bench& bench, std::size_t benchIndex, int floor)
{
    if (IsFull(floor) || benchIndex >= bench.Size())
        return false;

    std::shared_ptr<Player> player = bench.Take(benchIndex);
    if (!player)
        return false;
    mMembers.push_back(std::move(player));
    return true;
}

bool Party::ReturnToBench(Bench& bench, std::size_t memberIndex)
{
    if (bench.IsFull() || memberIndex >= mMembers.size())
        return false;

    std::shared_ptr<Player> player = std::move(mMembers[memberIndex]);
    mMembers.erase(mMembers.begin() + memberIndex);
    if (!bench.Add(player))
    {
        mMembers.insert(mMembers.begin() + memberIndex, std::move(player));
        return false;
    }
    return true;
}

bool Party::RemoveMember(std::size_t memberIndex)
{
    if (memberIndex >= mMembers.size())
        return false;
    mMembers.erase(mMembers.begin() + memberIndex);
    return true;
}
