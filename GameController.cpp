#include <cstdlib>
#include "GameController.h"
#include "PlayerFactory.h"
#define NOMINMAX
#include <Windows.h>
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
    initialized = true;
}

void GameController::Update()
{
    Tower::Shop& shop = gamemodel.GetShop();
    //  ゲーム開始時にショップを開く
    shop.Open(0);
    VisitShop(shop, 1);

    floorcontroller.Run(
        gamemodel.GetShop(),
        [this](int floor) { return RunTestBattle(floor); },
        [this](Tower::Shop& shop)
        {
            const int target_floor =
                std::min(floormodel.CurrentFloor() + 1, FloorModel::LastFloor);
            VisitShop(shop,target_floor);
        },
        std::cout);
}

void GameController::Draw()
{
    gameview.Draw(gamemodel, std::cout);
    floorcontroller.ShowCurrentFloor(std::cout);
}

bool GameController::RunTestBattle(int floor)
{
    std::cout << "Floor " << floor << " boss battle.\n";
    WaitForSpace("[Test] Press Space to win this battle.");
    return true;
}

void GameController::VisitShop(Tower::Shop& shop,int target_floor)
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
            VisitFormation(target_floor);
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

void GameController::VisitFormation(int target_floor)
{
    

    while (true)
    {
        gameview.DrawFormation(gamemodel, target_floor, std::cout);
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
                gamemodel.GetBench(), index, target_floor);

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

void GameController::WaitForSpace(const char* prompt)
{
    const HANDLE console_input = GetStdHandle(STD_INPUT_HANDLE);

    std::cout << prompt << std::endl;

    INPUT_RECORD input{};
    DWORD events_read = 0;

    while (ReadConsoleInputW(console_input, &input, 1, &events_read))
    {
        if (input.EventType != KEY_EVENT ||
            input.Event.KeyEvent.wVirtualKeyCode != VK_SPACE)
        {
            continue;
        }

        const bool was_down = space_down;
        space_down = input.Event.KeyEvent.bKeyDown != FALSE;

        if (space_down && !was_down)
        {
            return;
        }
    }

    throw std::runtime_error("Could not read console input.");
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