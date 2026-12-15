#include "Party.h"

#include <algorithm>
#include <utility>

namespace
{
    constexpr std::size_t BenchCapacity = 8; // ベンチの枠数（Issue #20）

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

bool Party::DeployFromBench(PlayerList& bench, std::size_t benchIndex, int floor)
{
    if (IsFull(floor))
        return false;

    return MovePlayer(bench, benchIndex, mMembers);
}

bool Party::ReturnToBench(PlayerList& bench, std::size_t memberIndex)
{
    if (bench.size() >= BenchCapacity)
        return false;

    return MovePlayer(mMembers, memberIndex, bench);
}
