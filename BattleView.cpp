#include "BattleView.h"

#include <ostream>

void BattleView::DrawStatus(const Battle& battle, std::ostream& output) const
{
    output << "--- Round " << battle.GetRound() << " ---\n";
    output << battle.GetEnemy().GetStatus() << "\n";
    output << "  次の行動：" << battle.GetEnemy().GetIntent() << "\n";

    const auto& fighters = battle.GetFighters();
    for (std::size_t i = 0; i < fighters.size(); ++i)
    {
        const Battle::FighterState& fighter = fighters[i];
        const Player& player = *fighter.player;
        output << "  " << (i + 1) << ". " << player.GetName() << " ★ "
               << player.GetStar() << "  HP " << player.GetHp() << "/"
               << player.GetMaxHp() << "  MP " << player.GetMp() << "/"
               << player.GetMaxMp();
        if (player.IsDead())
        {
            output << "  [戦闘不能]";
        }
        if (fighter.bind > 0)
        {
            output << "  [捕縛 " << fighter.bind << "]";
        }
        if (fighter.corrosion > 0)
        {
            output << "  [腐食 " << fighter.corrosion << "]";
        }
        if (fighter.infection > 0)
        {
            output << "  [侵食 " << fighter.infection << "％]";
        }
        if (fighter.defending)
        {
            output << "  [防御中]";
        }
        if (fighter.trapped > 0)
        {
            output << "  [取り込み " << fighter.trapped << "]";
        }
        output << "\n";
    }
}

void BattleView::DrawLog(const Battle& battle, std::ostream& output,
                         std::size_t from) const
{
    const auto& log = battle.GetLog();
    for (std::size_t i = from; i < log.size(); ++i)
    {
        output << log[i] << "\n";
    }
}

void BattleView::DrawCommands(const Battle& battle, std::size_t fighterIndex,
                              std::ostream& output) const
{
    const Battle::FighterState& fighter = battle.GetFighters()[fighterIndex];
    const Player& player = *fighter.player;

    output << player.GetName() << " の行動を選んでください。\n";
    if (fighter.bind > 0)
    {
        output << "  1: もがく（捕縛の耐久を " << player.GetAttack() << " 減らす）\n";
        return;
    }

    output << "  1: 通常攻撃\n";
    output << "  2: 特殊技\n";
    output << "  3: アイテム\n";
    output << "  4: 防御\n";
}

void BattleView::DrawSkillCommands(const Battle& battle, std::size_t fighterIndex,
                                   std::ostream& output) const
{
    const Player& player = *battle.GetFighters()[fighterIndex].player;
    output << "【特殊技】\n";
    const auto& skills = player.GetSkillList();
    for (std::size_t i = 0; i < skills.size(); ++i)
    {
        output << "  " << (i + 1) << ": " << skills[i].name << "（MP "
               << skills[i].mpCost << "）";
        if (player.GetMp() < skills[i].mpCost)
        {
            output << " [MP不足]";
        }
        output << "\n";
    }
    output << "  0: 戻る\n";
}

void BattleView::DrawItemCommands(const ItemBag& bag, std::ostream& output) const
{
    output << "【アイテム】\n";
    for (int i = 0; i < ITEM_COUNT; ++i)
    {
        const enum_item item = static_cast<enum_item>(i);
        output << "  " << (i + 1) << ": " << Item::GetData(item).GetName()
               << " ×" << bag.GetItemCount(item) << "\n";
    }
    output << "  0: 戻る\n";
}

void BattleView::DrawResult(const Battle& battle, std::ostream& output) const
{
    if (battle.GetResult() == Battle::Result::Victory)
    {
        output << battle.GetEnemy().GetName() << " を倒した！\n";
    }
    else if (battle.GetResult() == Battle::Result::Defeat)
    {
        output << "味方は全滅した……\n";
    }
}
