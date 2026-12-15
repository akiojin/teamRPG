// 開発者コマンドプロンプトでプロジェクト直下から単独で実行する。
// cl /EHsc tests\PartyTests.cpp Party.cpp Player.cpp PlayerFactory.cpp Skill.cpp && PartyTests.exe
#include "../Party.h"
#include "../PlayerFactory.h"

#include <cassert>

int main()
{
    Party party;
    auto first = PlayerFactory::CreatePlayer(1);
    auto second = PlayerFactory::CreatePlayer(1); // 同じIDの別個体
    Party::PlayerList bench = { first, second, PlayerFactory::CreatePlayer(2),
        PlayerFactory::CreatePlayer(3), PlayerFactory::CreatePlayer(4) };

    const auto initial = bench;
    assert(!party.DeployFromBench(bench, 0, 0));
    assert(!party.DeployFromBench(bench, bench.size(), 1));
    assert(!party.ReturnToBench(bench, 0));
    assert(bench == initial && party.GetMembers().empty());

    assert(party.DeployFromBench(bench, 1, 1));
    assert(party.DeployFromBench(bench, 0, 1));
    assert(party.GetMembers()[0] == second && party.GetMembers()[1] == first);

    for (int floor = 1; floor <= 10; ++floor)
    {
        const std::size_t limit = floor == 1 ? 2 : floor == 2 ? 3 : 4;
        assert(Party::GetDeployLimit(floor) == limit);
        if (floor == 2 || floor == 3)
            assert(party.DeployFromBench(bench, 0, floor));

        const auto members = party.GetMembers();
        const auto waiting = bench;
        assert(members.size() == limit && party.IsFull(floor));
        assert(!party.DeployFromBench(bench, 0, floor));
        assert(!party.ReturnToBench(bench, members.size()));
        assert(party.GetMembers() == members && bench == waiting);
    }

    first->SetStar(2);
    first->TakeDamage(7);
    const int hp = first->GetHp();
    assert(party.ReturnToBench(bench, 1));
    assert(bench.back() == first && party.GetMembers()[1] == initial[2]);
    assert(party.DeployFromBench(bench, 1, 3));
    assert(party.GetMembers().back() == first);
    assert(first->GetHp() == hp && first->GetStar() == 2);

    while (bench.size() < 8)
        bench.push_back(PlayerFactory::CreatePlayer(5));
    const auto fullBench = bench;
    assert(!party.ReturnToBench(bench, 0));
    assert(bench == fullBench && party.GetMembers().size() == 4);

    Party other;
    Party::PlayerList invalid = { nullptr, first, first };
    assert(!other.DeployFromBench(invalid, 0, 1));
    assert(!other.DeployFromBench(invalid, 1, 1));
    assert(other.GetMembers().empty() && invalid.size() == 3);
}
