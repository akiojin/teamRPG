#pragma once

#include <cstddef>
#include <memory>
#include <utility>
#include <vector>

class Player;

// ベンチ（Issue #20）。出撃していないキャラを最大8人まで保持する。
// 出撃枠との移動は Party 側（DeployFromBench / ReturnToBench）が行う。
class Bench
{
public:
    using PlayerList = std::vector<std::shared_ptr<Player>>;

    static constexpr std::size_t Capacity = 8; // ベンチの枠数

    const PlayerList& GetMembers() const { return mMembers; }
    std::size_t Size() const { return mMembers.size(); }
    bool IsEmpty() const { return mMembers.empty(); }
    bool IsFull() const { return mMembers.size() >= Capacity; }

    // ベンチに追加する。満員や空のキャラ、同一実体の重複なら false。
    bool Add(std::shared_ptr<Player> player);

    // 番号（0始まり）のキャラを取り出して返す。範囲外なら nullptr。
    std::shared_ptr<Player> Take(std::size_t index);

    // 番号（0始まり）のキャラをベンチから消す（合成で消費するとき用）。
    bool Remove(std::size_t index);

    // 旧コード（ベンチを一覧として直接触っていた部分）との互換用。
    bool empty() const { return IsEmpty(); }
    std::size_t size() const { return Size(); }
    void push_back(std::shared_ptr<Player> player) { Add(std::move(player)); }

private:
    PlayerList mMembers;
};
