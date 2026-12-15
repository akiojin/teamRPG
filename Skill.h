#pragma once

#include <string>
#include <vector>

// 技の対象範囲。
enum class SkillTarget
{
    Single, // 敵1体
    All     // 敵全体
};

// キャラ固有の攻撃（技）1つ分のデータ。
// 数値はすべて仮の値。バランス調整はここを書き換えるだけでいい。
struct Skill
{
    std::string name;       // 技名
    double powerRate;       // 威力倍率（攻撃力 × この倍率 − 相手の防御力）
    int mpCost;             // 消費MP
    SkillTarget target;     // 対象範囲
};

// キャラ名から、そのキャラの固有技3つを返す。
// 未登録の名前は Default の3つを返す。
const std::vector<Skill>& GetSkills(const std::string& characterName);
