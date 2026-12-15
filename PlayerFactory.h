#pragma once

#include <memory>
#include <string>
#include <vector>
#include "Player.h"
#include "PlayerData.h"

// プレイヤーの生成クラス（Issue #18）。
// キャラの基礎データ表を持ち、名前またはIDから Player を生成する。
class PlayerFactory
{
public:
    // インスタンス化は禁止し、静的な生成関数だけを使う。
    PlayerFactory() = delete;

    // 名前から生成する。未登録の名前は Default のデータで生成する。
    static std::shared_ptr<Player> CreatePlayer(const std::string& name);
    // IDから生成する。未登録のIDは Default のデータで生成する。
    static std::shared_ptr<Player> CreatePlayer(int id);

    // 基礎データの参照（ショップの UnitPool への登録などに使う）。
    static const PlayerData& GetData(const std::string& name);
    static const PlayerData& GetData(int id);
    // 全キャラ分の基礎データ。
    static const std::vector<PlayerData>& GetDataList();
};
