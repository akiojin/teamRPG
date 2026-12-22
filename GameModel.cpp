#include "GameModel.h"
#include "GameModel.h"

GameModel::GameModel()
    : unitpool(Tower::UnitPool::FromPlayerFactory())
    , shop(unitpool, 0)
{
}

Tower::Shop& GameModel::GetShop()
{
    return shop;
}

const Tower::Shop& GameModel::GetShop() const
{
    return shop;
}

Party& GameModel::GetParty()
{
    return party;
}

const Party& GameModel::GetParty() const
{
    return party;
}

Party::PlayerList& GameModel::GetBench()
{
    return bench;
}

const Party::PlayerList& GameModel::GetBench() const
{
    return bench;
}

ExpMoneyData& GameModel::GetExpMoneyData()
{
    return expmoneydata;
}

const ExpMoneyData& GameModel::GetExpMoneyData() const
{
    return expmoneydata;
}
ItemBag& GameModel::GetItemBag()
{
    return itembag;
}

const ItemBag& GameModel::GetItemBag() const
{
    return itembag;
}
