#include "PlayerFactory.h"

// キャラごとの基礎データ表。
// 並びは ID・名前・最大HP・最大MP・攻撃力・防御力・スピード・クリティカル率(％)・クリティカル倍率・コスト（レア度：1～5）の順。
// ※数値はすべて仮の値。バランスを見て調整すること。
const std::vector<PlayerData>& PlayerFactory::GetDataList()
{
    static const std::vector<PlayerData> table = {
        { 1, "初号機",    120, 30, 22, 8,  8,  10, 1.5, 4 },
        { 2, "零号機",    140, 20, 18, 12, 6,  5,  1.5, 3 },
        { 3, "二号機",    110, 30, 25, 6,  10, 15, 1.5, 4 },
        { 4, "三号機",    115, 25, 21, 8,  9,  10, 1.5, 3 },
        { 5, "4号機",     105, 35, 20, 7,  11, 10, 1.5, 3 },
        { 6, "仮設5号機", 130, 20, 20, 10, 7,  10, 1.5, 2 },
        { 7, "Mark.06",   125, 40, 23, 9,  9,  10, 1.5, 5 },
        { 8, "8号機",     100, 30, 19, 6,  13, 20, 1.5, 3 },
        { 9, "カヲル",    90,  50, 24, 5,  12, 15, 1.5, 5 },
        { 10, "量産型",   90,  20, 16, 4,  9,  10, 1.5, 1 },
        { 0, "Default",   100, 30, 20, 5,  10, 10, 1.5, 1 },
    };
    return table;
}

const PlayerData& PlayerFactory::GetData(const std::string& name)
{
    const auto& table = GetDataList();
    for (const auto& data : table)
        if (data.name == name) return data;
    return table.back(); // 未登録は Default
}

const PlayerData& PlayerFactory::GetData(int id)
{
    const auto& table = GetDataList();
    for (const auto& data : table)
        if (data.id == id) return data;
    return table.back(); // 未登録は Default
}

std::shared_ptr<Player> PlayerFactory::CreatePlayer(const std::string& name)
{
    auto player = std::make_shared<Player>();
    player->Init(GetData(name));
    return player;
}

std::shared_ptr<Player> PlayerFactory::CreatePlayer(int id)
{
    auto player = std::make_shared<Player>();
    player->Init(GetData(id));
    return player;
}
