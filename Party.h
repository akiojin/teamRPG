#pragma once

#include <cstddef>
#include <memory>
#include <vector>

#include "Bench.h"

class Player;

// 出撃中のキャラだけを保持する。ベンチは Bench クラス（Issue #20）が保持する。
class Party
{
public:
    using PlayerList = std::vector<std::shared_ptr<Player>>;

    // FloorModel::CurrentFloor() の値を渡す。1階未満では出撃できない。
    static std::size_t GetDeployLimit(int floor);
    bool IsFull(int floor) const;
    const PlayerList& GetMembers() const { return mMembers; }

    // 番号は0始まり。移動先の末尾に追加し、移動元は前に詰める。
    // 満員や番号の範囲外などで移動できない場合は、両方の一覧を変えずに false を返す。
    bool DeployFromBench(Bench& bench, std::size_t benchIndex, int floor);
    bool ReturnToBench(Bench& bench, std::size_t memberIndex);

    // 番号（0始まり）のキャラを出撃枠から消す（合成で消費するとき用）。
    bool RemoveMember(std::size_t memberIndex);

private:
    PlayerList mMembers;
};
