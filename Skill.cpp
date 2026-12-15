#include "Skill.h"

#include <unordered_map>

// キャラごとの固有技テーブル。
// 各キャラ3つずつ：
//   1つ目 … 弱い技（消費MPなし）
//   2つ目 … 中くらいの技（消費MP 5）
//   3つ目 … 強い技（消費MP 10）
// ※技名・数値はすべて仮。後で調整しやすいよう、ここに集めてある。
namespace
{
    const std::unordered_map<std::string, std::vector<Skill>>& GetSkillTable()
    {
        static const std::unordered_map<std::string, std::vector<Skill>> table = {
            { "初号機", {
                { "プログレッシブナイフ", 1.0, 0,  SkillTarget::Single },
                { "パレットライフル",     1.4, 5,  SkillTarget::Single },
                { "暴走",                 2.0, 10, SkillTarget::Single },
            } },
            { "零号機", {
                { "プログレッシブナイフ",   1.0, 0,  SkillTarget::Single },
                { "ポジトロンライフル",     1.4, 5,  SkillTarget::Single },
                { "一斉射撃",               1.2, 10, SkillTarget::All },
            } },
            { "二号機", {
                { "双刀斬り",         1.0, 0,  SkillTarget::Single },
                { "サンダースピア",   1.4, 5,  SkillTarget::Single },
                { "空中斬撃",         2.0, 10, SkillTarget::Single },
            } },
            { "三号機", {
                { "腕の一撃",   1.0, 0,  SkillTarget::Single },
                { "咆哮",       1.2, 5,  SkillTarget::All },
                { "暴走パンチ", 2.0, 10, SkillTarget::Single },
            } },
            { "4号機", {
                { "高速突撃",             1.0, 0,  SkillTarget::Single },
                { "レプリカの槍",         1.4, 5,  SkillTarget::Single },
                { "S2機関解放",           2.0, 10, SkillTarget::Single },
            } },
            { "仮設5号機", {
                { "ランス攻撃",     1.0, 0,  SkillTarget::Single },
                { "クローアーム",   1.4, 5,  SkillTarget::Single },
                { "捨て身の一撃",   2.0, 10, SkillTarget::Single },
            } },
            { "Mark.06", {
                { "カシウスの槍",   1.0, 0,  SkillTarget::Single },
                { "月光の一撃",     1.4, 5,  SkillTarget::Single },
                { "静かなる終焉",   2.0, 10, SkillTarget::Single },
            } },
            { "8号機", {
                { "ハンドガン連射", 1.0, 0,  SkillTarget::Single },
                { "ライフル狙撃",   1.4, 5,  SkillTarget::Single },
                { "支援射撃",       1.2, 10, SkillTarget::All },
            } },
            { "カヲル", {
                { "光の槍",               1.0, 0,  SkillTarget::Single },
                { "A.T.フィールドバースト", 1.4, 5,  SkillTarget::Single },
                { "終止符",               2.0, 10, SkillTarget::Single },
            } },
            { "量産型", {
                { "ランス突き",           1.0, 0,  SkillTarget::Single },
                { "ロンギヌスの槍(コピー)", 1.4, 5,  SkillTarget::Single },
                { "群れの襲撃",           1.2, 10, SkillTarget::All },
            } },
            { "Default", {
                { "たたかう",   1.0, 0,  SkillTarget::Single },
                { "強攻撃",     1.4, 5,  SkillTarget::Single },
                { "必殺技",     2.0, 10, SkillTarget::Single },
            } },
        };
        return table;
    }
} // namespace

const std::vector<Skill>& GetSkills(const std::string& characterName)
{
    const auto& table = GetSkillTable();
    const auto it = table.find(characterName);
    return (it != table.end()) ? it->second : table.at("Default");
}
