#pragma once

#include <cstddef>
#include <iosfwd>

#include "Battle.h"
#include "Item.h"

// バトルのビュー（Issue #8）。
// 味方と敵の状態、攻撃とダメージのログを表示するだけ。計算と入力はしない。
class BattleView
{
public:
    // ラウンド数、敵の状態と次の行動、味方のHP・MP・星・状態異常を表示する。
    void DrawStatus(const Battle& battle, std::ostream& output) const;

    // ログの from 行目から最後までを表示する。
    void DrawLog(const Battle& battle, std::ostream& output, std::size_t from) const;

    // 1段階目のコマンド（通常攻撃／特殊技／アイテム）を表示する。
    void DrawCommands(const Battle& battle, std::size_t fighterIndex,
                      std::ostream& output) const;

    // 2段階目の特殊技一覧（技名と消費MP、0で戻る）を表示する。
    void DrawSkillCommands(const Battle& battle, std::size_t fighterIndex,
                           std::ostream& output) const;

    // 2段階目のアイテム一覧（名前と所持数、0で戻る）を表示する。
    void DrawItemCommands(const ItemBag& bag, std::ostream& output) const;

    // 勝利／敗北を表示する。
    void DrawResult(const Battle& battle, std::ostream& output) const;
};
