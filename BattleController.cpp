#include "BattleController.h"

#include <cstddef>
#include <istream>
#include <ostream>
#include <string>

#include "Battle.h"
#include "EnemyFactory.h"
#include "ExpMoneyData.h"
#include "Item.h"

namespace
{
// 無限ループ防止の上限ラウンド。超えたら敗北扱いにする。
constexpr int MaxRounds = 100;

// 分裂したイスラフェルの攻撃部位を選ぶ。入力が読めなければ Body を返す。
HitPart ChoosePart(std::istream& input, std::ostream& output)
{
    while (true)
    {
        output << "攻撃部位を選んでください。  A: 甲  B: 乙\n";
        output.flush();
        std::string command;
        if (!(input >> command))
        {
            return HitPart::Body;
        }
        if (command == "A" || command == "a")
        {
            return HitPart::Alpha;
        }
        if (command == "B" || command == "b")
        {
            return HitPart::Beta;
        }
        output << "Invalid command.\n";
    }
}
} // namespace

bool BattleController::Run(const Party::PlayerList& members, int floor,
                           ItemBag& bag, ExpMoneyData& money,
                           std::istream& input, std::ostream& output)
{
    auto enemy = CreateEnemy(floor - 1);
    if (!enemy)
    {
        output << "Floor " << floor << " の敵が見つかりません。\n";
        return false;
    }
    if (members.empty())
    {
        output << "出撃中の味方がいません。\n";
        return false;
    }

    Battle battle(members, std::move(enemy));
    output << "Floor " << floor << " boss battle: " << battle.GetEnemy().GetName()
           << "\n";

    std::size_t shownLog = 0;
    const auto showNewLog = [&]() {
        view.DrawLog(battle, output, shownLog);
        shownLog = battle.GetLog().size();
    };

    while (!battle.IsFinished())
    {
        if (battle.GetRound() > MaxRounds)
        {
            output << "決着がつかなかった……\n";
            return false;
        }
        view.DrawStatus(battle, output);

        // 味方の行動（SPDが高い順）。
        for (const std::size_t fighterIndex : battle.GetTurnOrder())
        {
            if (battle.IsFinished())
            {
                break;
            }
            const bool canAct = battle.BeginFighterTurn(fighterIndex);
            showNewLog();
            if (!canAct)
            {
                continue;
            }

            // コマンド入力（2段階メニュー）。
            // 1段階目: 1=通常攻撃 2=特殊技 3=アイテム 4=防御（捕縛中は1=もがく）
            // 2段階目: 技／アイテムを選ぶ。0で1段階目に戻る。
            // 無効な入力やMP不足、使えないアイテムのときは選び直す。
            while (true)
            {
                view.DrawCommands(battle, fighterIndex, output);
                output.flush();
                std::string command;
                if (!(input >> command))
                {
                    return false; // 入力が途切れたら敗北扱いで抜ける
                }

                const bool bound = battle.GetFighters()[fighterIndex].bind > 0;
                bool acted = false;
                if (bound)
                {
                    acted = command == "1" && battle.PlayerStruggle(fighterIndex);
                }
                else if (command == "1")
                {
                    const HitPart part = battle.NeedsPartSelection()
                                             ? ChoosePart(input, output)
                                             : HitPart::Body;
                    acted = battle.PlayerNormalAttack(fighterIndex, part);
                }
                else if (command == "2")
                {
                    view.DrawSkillCommands(battle, fighterIndex, output);
                    output.flush();
                    std::string sub;
                    if (!(input >> sub))
                    {
                        return false;
                    }
                    if (sub == "0")
                    {
                        continue; // 1段階目に戻る
                    }
                    if (sub.size() == 1 && sub[0] >= '1' && sub[0] <= '3')
                    {
                        const HitPart part = battle.NeedsPartSelection()
                                                 ? ChoosePart(input, output)
                                                 : HitPart::Body;
                        acted = battle.PlayerUseSkill(
                            fighterIndex, static_cast<std::size_t>(sub[0] - '1'), part);
                    }
                }
                else if (command == "3")
                {
                    view.DrawItemCommands(bag, output);
                    output.flush();
                    std::string sub;
                    if (!(input >> sub))
                    {
                        return false;
                    }
                    if (sub == "0")
                    {
                        continue; // 1段階目に戻る
                    }
                    if (sub.size() == 1 && sub[0] >= '1' &&
                        sub[0] - '1' < ITEM_COUNT)
                    {
                        const enum_item item =
                            static_cast<enum_item>(sub[0] - '1');
                        Player& player = *battle.GetFighters()[fighterIndex].player;
                        acted = bag.Use_Item(item, player, money);
                        if (acted)
                        {
                            output << Item::GetData(item).GetName()
                                << " を使った。\n";
                            output << player.GetName() << " のHP "
                                << player.GetHp() << "/" << player.GetMaxHp() << "\n";
                        }
                    }
                }

                else if (command == "4")
                {
                    acted = battle.PlayerDefend(fighterIndex);
                }

                showNewLog();
                if (acted)
                {
                    break;
                }
                output << "その行動は選べません。\n";
            }
        }

        if (!battle.IsFinished())
        {
            battle.EnemyTurn();
            showNewLog();
            battle.NextRound();
        }
    }

    view.DrawResult(battle, output);
    return battle.GetResult() == Battle::Result::Victory;
}
