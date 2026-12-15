#pragma once

#include <cstddef>
#include <memory>
#include <vector>

class Player;

// 出撃中のキャラだけを保持する。ベンチの一覧は呼び出し側が管理する。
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
    bool DeployFromBench(PlayerList& bench, std::size_t benchIndex, int floor);
    bool ReturnToBench(PlayerList& bench, std::size_t memberIndex);

private:
    PlayerList mMembers;
};
