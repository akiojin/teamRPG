#include "BattleController.h"

#include <cstddef>
#include <istream>
#include <ostream>
#include <string>

#include "Battle.h"
#include "EnemyFactory.h"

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

            // コマンド入力。無効な入力やMP不足のときは選び直す。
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
                    acted = command == "0" && battle.PlayerStruggle(fighterIndex);
                }
                else if (command == "0")
                {
                    const HitPart part = battle.NeedsPartSelection()
                                             ? ChoosePart(input, output)
                                             : HitPart::Body;
                    acted = battle.PlayerNormalAttack(fighterIndex, part);
                }
                else if (command.size() == 1 && command[0] >= '1' &&
                         command[0] <= '3')
                {
                    const HitPart part = battle.NeedsPartSelection()
                                             ? ChoosePart(input, output)
                                             : HitPart::Body;
                    acted = battle.PlayerUseSkill(
                        fighterIndex, static_cast<std::size_t>(command[0] - '1'), part);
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
