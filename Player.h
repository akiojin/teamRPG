#pragma once

#include <string>
#include <vector>
#include "PlayerData.h"
#include "Skill.h"

// プレイヤーのキャラクター実体（Issue #3）。
// PlayerData からステータスを受け取って保持し、戦闘中の状態（現在HP・MP、星）を管理する。
// 生成は PlayerFactory::CreatePlayer() から行う。
class Player
{
public:
    Player() = default;

    // PlayerData で初期化する。星は1、HP・MPは最大値になる。
    void Init(const PlayerData& data);

    // 基本情報
    int GetId() const { return mData.id; }
    const std::string& GetName() const { return mData.name; }
    int GetCost() const { return mData.cost; } // コスト（レア度：1～5）
    int GetStar() const { return mStar; }      // 星の数（1～3、初期値は星1）

    // ステータス取得（星の倍率を反映した現在の値）
    int GetMaxHp() const { return mMaxHp; }
    int GetMaxMp() const { return mMaxMp; }
    int GetHp() const { return mHp; }
    int GetMp() const { return mMp; }
    int GetAttack() const { return mAttack; }
    int GetDefense() const { return mDefense; }
    int GetSpeed() const { return mSpeed; }
    int GetCritRate() const { return mData.critRate; }
    double GetCritMultiplier() const { return mData.critMultiplier; }

    bool IsDead() const { return mHp <= 0; }

    // 星を設定し、ステータスを星に応じた倍率で再計算する（HP・MPは全回復する）。
    // 星1＝等倍、星2＝1.5倍、星3＝2倍（仮の値。Player.cpp の倍率表で調整できる）。
    void SetStar(int star);

    // 攻撃結果。ダメージ量と、クリティカルだったかどうかを返す。
    struct AttackResult
    {
        int damage;
        bool critical;
    };

    // 通常攻撃のダメージ計算。攻撃力 − 相手の防御力、
    // クリティカル率で抽選し、当たれば自分のクリティカル倍率を掛ける。
    AttackResult CalcAttackDamage(int targetDefense) const;

    // このキャラの固有技3つを返す。
    const std::vector<Skill>& GetSkillList() const;

    // 固有技を使う。MPが足りない・番号が範囲外なら false を返し、何もしない。
    // 成功したらMPを消費し、ダメージ結果を result に入れる。
    bool UseSkill(size_t skillIndex, int targetDefense, AttackResult& result);

    // ダメージを受ける。HPは0未満にならない。
    void TakeDamage(int amount);

    // 回復処理。最大値を超えない。戻り値は実際に回復した量。
    int HealHp(int amount);
    int HealMp(int amount);

    // MPを消費する。足りなければ消費せず false を返す。
    bool UseMp(int amount);

private:
    // 星の倍率を基礎ステータスへ反映し、HP・MPを全回復する。
    void ApplyStar();

    PlayerData mData{}; // 基礎データ（ID・名前・基礎ステータス・コスト）
    int mStar = 1;      // 星の数（1～3）

    int mMaxHp = 0;
    int mMaxMp = 0;
    int mHp = 0;
    int mMp = 0;
    int mAttack = 0;
    int mDefense = 0;
    int mSpeed = 0;
};

// 所持キャラ数から星の数を計算する。
// 星2＝星1が3体、星3＝星1が9体（星2が3体）分。
// ※本来は合成クラス（Issue #21）の担当。担当が決まるまでの暫定置き場。
int StarFromCopies(int copies);
