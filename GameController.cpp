#include <cstdlib>
#include "GameController.h"

#include "BattleController.h"
#include "PlayerFactory.h"
#include "Item.h"
#include <random>

#include <algorithm>
#include <cstddef>
#include <iostream>
#include <stdexcept>
#include <string>

GameController::GameController()
    : floorcontroller(floormodel, floorview)
{
}

void GameController::Init()
{
    if (initialized)
    {
        return;
    }

    // 開始時の所持金。
    gamemodel.GetExpMoneyData().AddMoney(15);
    // 開始時のアイテム（仮）。
    gamemodel.GetItemBag().Get_Item(ITEM_HP_POTION, 2);
    gamemodel.GetItemBag().Get_Item(ITEM_MP_POTION, 1);

    // 初期パーティ。1階の出撃上限（2人）に合わせて初号機と零号機を出撃させる。
    if (gamemodel.GetParty().GetMembers().empty() && gamemodel.GetBench().empty())
    {
        gamemodel.GetBench().push_back(PlayerFactory::CreatePlayer(1)); // 初号機
        gamemodel.GetBench().push_back(PlayerFactory::CreatePlayer(2)); // 零号機
        gamemodel.GetParty().DeployFromBench(gamemodel.GetBench(), 0, 1);
        gamemodel.GetParty().DeployFromBench(gamemodel.GetBench(), 0, 1);
    }
    initialized = true;
}

void GameController::Update()
{
    floorcontroller.Run(
        gamemodel.GetShop(),
        [this](int floor) { return RunBattle(floor); },
        [this](Tower::Shop& shop) { VisitShop(shop); },
        std::cout);
}

void GameController::Draw()
{
    gameview.Draw(gamemodel, std::cout);
    floorcontroller.ShowCurrentFloor(std::cout);
}

bool GameController::RunBattle(int floor)
{
    BattleController battle;
    const bool won = battle.Run(gamemodel.GetParty().GetMembers(), floor,
                                gamemodel.GetItemBag(),
                                gamemodel.GetExpMoneyData(), std::cin, std::cout);
    if (!won)
    {
        return false;
    }

    // 勝利報酬と回復（どちらも仮の値）。
    const int reward = 4 + floor;
    gamemodel.GetExpMoneyData().AddMoney(reward);
    std::cout << reward << "G を手に入れた。\n";
    for (const auto& member : gamemodel.GetParty().GetMembers())
    {
        member->HealHp(member->GetMaxHp() / 2);
        member->HealMp(member->GetMaxMp());
    }
    std::cout << "出撃中の味方のHPが半分、MPが全回復した。\n";
    // ボスドロップ（ItemBag 側で所持アイテムに追加される）。
    static std::mt19937 rng{ std::random_device{}() };
    const enum_item drop = gamemodel.GetItemBag().GetBossDrop(floor, rng);
    if (drop != ITEM_NONE)
    {
        std::cout << Item::GetData(drop).GetName() << " を手に入れた。\n";
    }
    return true;
}

void GameController::VisitShop(Tower::Shop& shop)
{
    while (true)
    {
        gameview.DrawShop(gamemodel, std::cout);
        std::cout.flush();

        char command = '\0';
        if (!(std::cin >> command))
        {
            return;
        }

        if (command == '0')
        {
            if (gamemodel.GetParty().GetMembers().empty() &&
                !gamemodel.GetBench().empty())
            {
                std::cout << "Party is empty. Press F to deploy.\n";
                continue;
            }

            std::system("cls");
            return;
        }

        if (command == 'F' || command == 'f')
        {
            VisitFormation();
        }
        else if (command >= '1' && command <= '5')
        {
            const int slot = command - '1';
            const int before = gamemodel.GetExpMoneyData().GetMoney();
            int gold = before;
            Tower::UnitId bought = Tower::NoUnit;

            const Tower::ShopResult result = shop.Buy(
                slot,
                gold,
                [this](Tower::UnitId id) { return CanReceive(id); },
                &bought);
            SyncGold(before, gold);

            if (result == Tower::ShopResult::Success)
            {
                gamemodel.GetBench().push_back(PlayerFactory::CreatePlayer(bought));
                std::cout << PlayerFactory::GetData(bought).name << " bought.\n";
            }
            else if (result == Tower::ShopResult::NotEnoughGold)
            {
                std::cout << "Not enough gold.\n";
            }
            else if (result == Tower::ShopResult::CannotReceive)
            {
                std::cout << "Bench is full.\n";
            }
            else if (result == Tower::ShopResult::EmptySlot)
            {
                std::cout << "That slot is empty.\n";
            }
            else
            {
                std::cout << "Cannot buy that slot.\n";
            }
        }
        else if (command == 'R' || command == 'r')
        {
            const int before = gamemodel.GetExpMoneyData().GetMoney();
            int gold = before;

            const Tower::ShopResult result = shop.Reroll(gold);
            SyncGold(before, gold);

            if (result == Tower::ShopResult::Success)
            {
                std::cout << "Rerolled.\n";
            }
            else
            {
                std::cout << "Not enough gold.\n";
            }
        }
        else if (command == 'L' || command == 'l')
        {
            shop.ToggleLock();
            std::cout << "Lock: " << (shop.IsLocked() ? "ON" : "OFF") << '\n';
        }
        else
        {
            std::cout << "Invalid command.\n";
        }
    }
}

void GameController::VisitFormation()
{
    const int next_floor = std::min(floormodel.CurrentFloor() + 1, FloorModel::LastFloor);

    while (true)
    {
        gameview.DrawFormation(gamemodel, next_floor, std::cout);
        std::cout.flush();

        std::string command;
        if (!(std::cin >> command))
        {
            return;
        }

        if (command == "0")
        {
            return;
        }

        if (command.size() != 2 || command[1] < '1' || command[1] > '8')
        {
            std::cout << "Invalid command.\n";
            continue;
        }

        const std::size_t index = static_cast<std::size_t>(command[1] - '1');

        if (command[0] == 'b' || command[0] == 'B')
        {
            const bool deployed = gamemodel.GetParty().DeployFromBench(
                gamemodel.GetBench(), index, next_floor);

            std::cout << (deployed ? "Deployed.\n" : "Cannot deploy.\n");
        }
        else if (command[0] == 'p' || command[0] == 'P')
        {
            if (gamemodel.GetBench().size() >= 8)
            {
                std::cout << "Bench is full.\n";
                continue;
            }

            const bool returned = gamemodel.GetParty().ReturnToBench(
                gamemodel.GetBench(), index);

            std::cout << (returned ? "Returned to bench.\n" : "Cannot return.\n");
        }
        else
        {
            std::cout << "Invalid command.\n";
        }
    }
}

bool GameController::CanReceive(Tower::UnitId) const
{
    return gamemodel.GetBench().size() < 8;
}

void GameController::SyncGold(int before, int after)
{
    if (after < before)
    {
        gamemodel.GetExpMoneyData().SpendMoney(before - after);
    }
    else if (after > before)
    {
        gamemodel.GetExpMoneyData().AddMoney(after - before);
    }
}