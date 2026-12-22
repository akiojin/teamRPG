#include "Battle.h"

#include <algorithm>
#include <utility>

#include "Angels.h"

namespace
{
// 状態異常の仮数値。バランス調整はここで行う。
constexpr int CorrosionDamagePerStack = 2; // 腐食1蓄積あたりのターン開始ダメージ
constexpr int MaxInfection = 100;          // 侵食率の上限（％）

bool IsAlive(const Battle::FighterState& fighter)
{
    return fighter.player && !fighter.player->IsDead();
}
} // namespace

Battle::Battle(Party::PlayerList members, std::unique_ptr<Enemy> enemy)
    : mEnemy(std::move(enemy))
{
    for (auto& member : members)
    {
        if (member)
        {
            mFighters.push_back(FighterState{member, 0, 0, 0, 0});
        }
    }
    UpdateResult();
}

std::vector<std::size_t> Battle::GetTurnOrder() const
{
    std::vector<std::size_t> order;
    for (std::size_t i = 0; i < mFighters.size(); ++i)
    {
        if (IsAlive(mFighters[i]))
        {
            order.push_back(i);
        }
    }
    std::stable_sort(order.begin(), order.end(), [this](std::size_t a, std::size_t b) {
        return mFighters[a].player->GetSpeed() > mFighters[b].player->GetSpeed();
    });
    return order;
}

bool Battle::NeedsPartSelection() const
{
    const auto* israfel = dynamic_cast<const Israfel*>(mEnemy.get());
    return israfel && israfel->IsSplit() && !mEnemy->IsDead();
}

bool Battle::BeginFighterTurn(std::size_t fighterIndex)
{
    if (IsFinished() || fighterIndex >= mFighters.size())
    {
        return false;
    }
    FighterState& fighter = mFighters[fighterIndex];
    if (!IsAlive(fighter))
    {
        return false;
    }
    fighter.defending = false; // 防御は次の自分のターン開始まで

    if (fighter.corrosion > 0)
    {
        const int damage = fighter.corrosion * CorrosionDamagePerStack;
        fighter.player->TakeDamage(damage);
        AddLog(fighter.player->GetName() + " は腐食で " + std::to_string(damage) +
               " ダメージを受けた。");
        UpdateResult();
        if (!IsAlive(fighter) || IsFinished())
        {
            return false;
        }
    }

    if (fighter.trapped > 0)
    {
        --fighter.trapped;
        AddLog(fighter.player->GetName() + " は取り込まれていて行動できない。");
        return false;
    }

    if (fighter.infection >= MaxInfection)
    {
        AddLog(fighter.player->GetName() + " は侵食されて行動できない。");
        return false;
    }

    return true;
}

bool Battle::PlayerNormalAttack(std::size_t fighterIndex, HitPart part)
{
    if (IsFinished() || fighterIndex >= mFighters.size() ||
        !IsAlive(mFighters[fighterIndex]) || mFighters[fighterIndex].bind > 0)
    {
        return false;
    }
    if (NeedsPartSelection() && part == HitPart::Body)
    {
        return false;
    }

    Player& player = *mFighters[fighterIndex].player;
    // 敵に防御力の概念はなく、ATフィールドがダメージを吸収するので防御は0で計算する。
    ApplyPlayerDamage(fighterIndex, player.CalcAttackDamage(0), "通常攻撃", part);
    return true;
}

bool Battle::PlayerUseSkill(std::size_t fighterIndex, std::size_t skillIndex, HitPart part)
{
    if (IsFinished() || fighterIndex >= mFighters.size() ||
        !IsAlive(mFighters[fighterIndex]) || mFighters[fighterIndex].bind > 0)
    {
        return false;
    }
    if (NeedsPartSelection() && part == HitPart::Body)
    {
        return false;
    }

    Player& player = *mFighters[fighterIndex].player;
    const auto& skills = player.GetSkillList();
    if (skillIndex >= skills.size())
    {
        return false;
    }

    Player::AttackResult result{};
    if (!player.UseSkill(skillIndex, 0, result))
    {
        AddLog(player.GetName() + " はMPが足りず " + skills[skillIndex].name +
               " を使えない。");
        return false;
    }
    ApplyPlayerDamage(fighterIndex, result, skills[skillIndex].name, part);
    return true;
}

bool Battle::PlayerStruggle(std::size_t fighterIndex)
{
    if (IsFinished() || fighterIndex >= mFighters.size() ||
        !IsAlive(mFighters[fighterIndex]))
    {
        return false;
    }
    FighterState& fighter = mFighters[fighterIndex];
    if (fighter.bind <= 0)
    {
        return false;
    }

    fighter.bind = std::max(0, fighter.bind - fighter.player->GetAttack());
    if (fighter.bind == 0)
    {
        AddLog(fighter.player->GetName() + " は捕縛を振りほどいた。");
    }
    else
    {
        AddLog(fighter.player->GetName() + " はもがいた。捕縛の耐久は残り " +
               std::to_string(fighter.bind) + "。");
    }
    return true;
}

bool Battle::PlayerDefend(std::size_t fighterIndex)
{
    if (IsFinished() || fighterIndex >= mFighters.size() ||
        !IsAlive(mFighters[fighterIndex]) || mFighters[fighterIndex].bind > 0)
    {
        return false;
    }
    FighterState& fighter = mFighters[fighterIndex];
    fighter.defending = true;
    AddLog(fighter.player->GetName() + " は防御の構えを取った。");
    return true;
}

void Battle::EnemyTurn()
{
    if (IsFinished())
    {
        return;
    }

    // TargetInfo の id は出撃枠の添字を使う（同じキャラが複数いても区別できる）。
    std::vector<TargetInfo> targets;
    for (std::size_t i = 0; i < mFighters.size(); ++i)
    {
        const FighterState& fighter = mFighters[i];
        if (IsAlive(fighter))
        {
            targets.push_back(TargetInfo{static_cast<int>(i), fighter.player->GetHp(),
                                         fighter.bind, fighter.infection,
                                         fighter.trapped});
        }
    }

    const ActionResult action = mEnemy->Act(targets);
    AddLog(mEnemy->GetName() + " の行動：" + action.message);
    ApplyEffects(action);
    UpdateResult();
}

void Battle::ApplyPlayerDamage(std::size_t fighterIndex,
                               const Player::AttackResult& result,
                               const std::string& actionName, HitPart part)
{
    Player& player = *mFighters[fighterIndex].player;
    const bool wasSplit = NeedsPartSelection();
    const HitResult hit = mEnemy->TakeDamage(result.damage, part);

    std::string line = player.GetName() + " の" + actionName + "！";
    if (result.critical)
    {
        line += " クリティカル！";
    }
    if (hit.fieldDamage > 0)
    {
        line += " ATフィールドに " + std::to_string(hit.fieldDamage) + " ダメージ。";
    }
    if (hit.hpDamage > 0)
    {
        line += " " + mEnemy->GetName() + " に " + std::to_string(hit.hpDamage) +
                " ダメージ。";
    }
    if (hit.fieldDamage == 0 && hit.hpDamage == 0)
    {
        line += " ダメージは通らなかった。";
    }
    if (!wasSplit && NeedsPartSelection())
    {
        line += " 甲・乙に分裂した！";
    }
    AddLog(line);
    UpdateResult();
}

void Battle::ApplyEffects(const ActionResult& action)
{
    for (const Effect& effect : action.effects)
    {
        if (effect.targetId < 0 ||
            static_cast<std::size_t>(effect.targetId) >= mFighters.size())
        {
            continue;
        }
        FighterState& fighter = mFighters[static_cast<std::size_t>(effect.targetId)];
        if (!IsAlive(fighter))
        {
            continue;
        }
        Player& player = *fighter.player;

        switch (effect.type)
        {
        case EffectType::Damage:
        {
            const int before = player.GetHp();
            // 防御中はダメージ半減（端数切り捨て、最低1）。
            const int value = fighter.defending
                                  ? std::max(1, effect.value / 2)
                                  : effect.value;
            player.TakeDamage(value);
            const int dealt = before - player.GetHp();
            AddLog(player.GetName() + " は " + std::to_string(dealt) +
                   " ダメージを受けた。" +
                   (fighter.defending ? "（防御で軽減）" : ""));
            // HP吸収などの敵側の反応（アルミサエル）に実ダメージを通知する。
            mEnemy->NotifyDamageDealt(effect.targetId, dealt);
            if (player.IsDead())
            {
                AddLog(player.GetName() + " は倒れた。");
            }
            break;
        }
        case EffectType::Corrosion:
            fighter.corrosion += effect.value;
            AddLog(player.GetName() + " の腐食が " +
                   std::to_string(fighter.corrosion) + " になった。");
            break;
        case EffectType::Bind:
            fighter.bind = std::max(fighter.bind, effect.value);
            AddLog(player.GetName() + " は捕縛された（耐久 " +
                   std::to_string(fighter.bind) + "）。");
            break;
        case EffectType::ReleaseBind:
            if (fighter.bind > 0)
            {
                fighter.bind = 0;
                AddLog(player.GetName() + " の捕縛が解けた。");
            }
            break;
        case EffectType::Trap:
            fighter.trapped = std::max(fighter.trapped, effect.value);
            AddLog(player.GetName() + " は取り込まれた（" +
                   std::to_string(fighter.trapped) + "ターン）。");
            break;
        case EffectType::Infection:
            fighter.infection =
                std::min(MaxInfection, fighter.infection + effect.value);
            AddLog(player.GetName() + " の侵食率が " +
                   std::to_string(fighter.infection) + "％になった。");
            break;
        }
    }
}

void Battle::UpdateResult()
{
    if (!mEnemy || mEnemy->IsDead())
    {
        mResult = Result::Victory;
        return;
    }
    const bool anyAlive =
        std::any_of(mFighters.begin(), mFighters.end(),
                    [](const FighterState& fighter) { return IsAlive(fighter); });
    mResult = anyAlive ? Result::Ongoing : Result::Defeat;
}
