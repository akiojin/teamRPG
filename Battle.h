#pragma once

#include <cstddef>
#include <memory>
#include <string>
#include <vector>

#include "Enemy.h"
#include "Party.h"
#include "Player.h"

// バトルのモデル（Issue #7）。
// 出撃中の味方と敵1体を保持し、ダメージ計算・状態異常・勝敗判定を行う。
// 描画と入力はしない（BattleView / BattleController の担当）。
//
// 敵は Enemy::Act() が返す Effect（Damage / Corrosion / Bind / Trap /
// Infection など）を味方へ適用する形になっているため、その受け皿として
// 味方1人分の状態異常を FighterState に持つ。
// 状態異常の数値はすべて仮の値。調整は Battle.cpp の定数で行う。
class Battle
{
public:
    enum class Result
    {
        Ongoing, // 戦闘中
        Victory, // 敵を倒した
        Defeat   // 味方が全滅した（出撃枠が空の場合も含む）
    };

    // 味方1人分の戦闘中の状態。player 本体は Party と共有する。
    struct FighterState
    {
        std::shared_ptr<Player> player;
        int bind = 0;      // 捕縛の耐久。0より大きい間は攻撃できず、もがいて減らす
        int corrosion = 0; // 腐食の蓄積。自分のターン開始時にダメージを受ける
        int infection = 0; // 侵食率（％）。100になると行動できない
        int trapped = 0;   // 取り込みの残りターン。0より大きい間は行動できない
        bool defending = false; // 防御中。次の自分のターン開始まで受けるダメージ半減
    };

    // members は出撃中の味方（ベンチは含めない）。enemy はこの階層の敵1体。
    Battle(Party::PlayerList members, std::unique_ptr<Enemy> enemy);

    Result GetResult() const { return mResult; }
    bool IsFinished() const { return mResult != Result::Ongoing; }
    int GetRound() const { return mRound; }

    const std::vector<FighterState>& GetFighters() const { return mFighters; }
    const Enemy& GetEnemy() const { return *mEnemy; }
    const std::vector<std::string>& GetLog() const { return mLog; }

    // 生存している味方の行動順（SPDが高い順、同速は出撃枠の順）。
    // 戻り値は GetFighters() の添字の一覧。
    std::vector<std::size_t> GetTurnOrder() const;

    // 敵が分裂していて、攻撃部位（甲／乙）の選択が必要かどうか。
    bool NeedsPartSelection() const;

    // 味方のターン開始処理。腐食ダメージと取り込み・侵食の判定を行う。
    // 行動できる（捕縛中でも「もがく」はできる）なら true、
    // このターンを飛ばすなら false を返す。
    bool BeginFighterTurn(std::size_t fighterIndex);

    // 通常攻撃。成功したら true。部位選択が必要なのに Body を指定した
    // 場合や、行動できない状態では false を返し、何もしない。
    bool PlayerNormalAttack(std::size_t fighterIndex, HitPart part = HitPart::Body);

    // 固有技（skillIndex は0～2）。MP不足・番号が範囲外なら false。
    bool PlayerUseSkill(std::size_t fighterIndex, std::size_t skillIndex,
                        HitPart part = HitPart::Body);

    // 捕縛中にもがく。捕縛の耐久を自分の攻撃力分だけ減らす。
    bool PlayerStruggle(std::size_t fighterIndex);

    // 防御する。次の自分のターン開始まで、敵から受けるダメージが半分になる。
    bool PlayerDefend(std::size_t fighterIndex);

    // 敵のターン。Enemy::Act() の結果を味方へ適用する。
    void EnemyTurn();

    // 次のラウンドへ進める。
    void NextRound() { ++mRound; }

private:
    void AddLog(const std::string& line) { mLog.push_back(line); }
    void ApplyPlayerDamage(std::size_t fighterIndex, const Player::AttackResult& result,
                           const std::string& actionName, HitPart part);
    void ApplyEffects(const ActionResult& action);
    void UpdateResult();

    std::vector<FighterState> mFighters;
    std::unique_ptr<Enemy> mEnemy;
    std::vector<std::string> mLog;
    Result mResult = Result::Ongoing;
    int mRound = 1;
};
