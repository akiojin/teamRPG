#include "GameController.h"

#include "PlayerFactory.h"

#include <Windows.h>

#include <iostream>
#include <stdexcept>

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

    // äJénéûÇÃèäéùã‡ÅB
    gamemodel.GetExpMoneyData().AddMoney(15);
    initialized = true;
}

void GameController::Update()
{
    floorcontroller.Run(
        gamemodel.GetShop(),
        [this](int floor) { return RunTestBattle(floor); },
        [this](Tower::Shop& shop) { VisitShop(shop); },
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
            return;
        }

        if (command >= '1' && command <= '5')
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