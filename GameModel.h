#pragma once

#include "ExpMoneyData.h"
#include "Item.h"
#include "Party.h"
#include "Player.h"
#include "Shop.h"

// ゲーム全体の状態を持つ。
// Shop は UnitPool への参照を持つため、unitpool を shop より前に宣言する。
class GameModel
{
public:
    GameModel();

    Tower::Shop& GetShop();
    const Tower::Shop& GetShop() const;

    Party& GetParty();
    const Party& GetParty() const;

    Party::PlayerList& GetBench();
    const Party::PlayerList& GetBench() const;

    ExpMoneyData& GetExpMoneyData();
    const ExpMoneyData& GetExpMoneyData() const;

    ItemBag& GetItemBag();
    const ItemBag& GetItemBag() const;

private:
    Tower::UnitPool unitpool;
    Tower::Shop shop;
    Party party;
    Party::PlayerList bench;
    ExpMoneyData expmoneydata;
    ItemBag itembag;
};