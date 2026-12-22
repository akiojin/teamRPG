#pragma once

#include <iosfwd>

#include "BattleView.h"
#include "Party.h"

class ExpMoneyData;
class ItemBag;

// バトルのコントロール（Issue #9）。
// SPDが高い順に味方の行動を進め、最後に敵を行動させる。
// 味方は攻撃方法（通常攻撃／固有技）を入力で選び、敵は Enemy::Act() の
// 行動パターンで動く。行動ごとに勝敗を確認し、決着したら終了する。
class BattleController
{
public:
    // floor 階層の敵（CreateEnemy(floor - 1)）と戦う。
    // 勝ったら true、負けたら false を返す。
    // bag と money はアイテム使用のために渡す（所持数が減り、効果が適用される）。
    bool Run(const Party::PlayerList& members, int floor, ItemBag& bag,
             ExpMoneyData& money, std::istream& input, std::ostream& output);

private:
    BattleView view;
};
