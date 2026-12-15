#pragma once

#include <string>

// プレイヤーのデータ定義（Issue #4）。
// このファイルは「データの形」だけを決めるもので、処理は持たない（.cpp はなし）。
// 実際のキャラクターの動作は Player クラス、生成は PlayerFactory が担当する。
struct PlayerData
{
    int id;                // キャラID
    std::string name;      // 名前
    int maxHp;             // 最大HP
    int maxMp;             // 最大MP
    int attack;            // 攻撃力（ATK）
    int defense;           // 防御力（DEF）
    int speed;             // スピード（SPD）
    int critRate;          // クリティカル率（CRIT、％）
    double critMultiplier; // クリティカル倍率（キャラごとに設定、初期値1.5）
    int cost;              // コスト（レア度：1～5）
};
