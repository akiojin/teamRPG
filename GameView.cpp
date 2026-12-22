#include "GameView.h"

#include "PlayerFactory.h"

#include <cstddef>
#include <ostream>

void GameView::Draw(const GameModel& model, std::ostream& output) const
{
    output << "Gold: " << model.GetExpMoneyData().GetMoney()
        << "  Bench: " << model.GetBench().Size() << "/" << Bench::Capacity
        << "  Party: " << model.GetParty().GetMembers().size() << '\n';
}

void GameView::DrawShop(const GameModel& model, std::ostream& output) const
{
    const Tower::Shop& shop = model.GetShop();

    output << "\n=== Shop ===\n";
    Draw(model, output);
    output << "Lock: " << (shop.IsLocked() ? "ON" : "OFF") << '\n';

    const auto& slots = shop.GetSlots();
    for (int i = 0; i < Tower::ShopSlotCount; ++i)
    {
        output << (i + 1) << ": ";

        if (slots[i] == Tower::NoUnit)
        {
            output << "---\n";
        }
        else
        {
            output << PlayerFactory::GetData(slots[i]).name
                << " (" << shop.GetSlotPrice(i) << "G)\n";
        }
    }

    output << "1-5: Buy  R: Reroll(" << Tower::RerollCost
        << "G)  L: Lock  F: Formation  0: Leave\n";
    output << "> ";
}

void GameView::DrawFormation(const GameModel& model, int next_floor, std::ostream& output) const
{
    const Party::PlayerList& party = model.GetParty().GetMembers();
    const Party::PlayerList& bench = model.GetBench().GetMembers();

    output << "\n=== Formation ===\n";
    output << "Next floor: " << next_floor
        << "  Party: " << party.size() << "/" << Party::GetDeployLimit(next_floor)
        << "  Bench: " << bench.size() << "/" << Bench::Capacity << "\n";

    output << "[Party]\n";
    if (party.empty())
    {
        output << "(empty)\n";
    }
    else
    {
        for (std::size_t i = 0; i < party.size(); ++i)
        {
            output << "p" << (i + 1) << ": " << party[i]->GetName()
                << "  Star " << party[i]->GetStar()
                << "  (" << party[i]->GetCost() << "G)\n";
        }
    }

    output << "[Bench]\n";
    if (bench.empty())
    {
        output << "(empty)\n";
    }
    else
    {
        for (std::size_t i = 0; i < bench.size(); ++i)
        {
            output << "b" << (i + 1) << ": " << bench[i]->GetName()
                << "  Star " << bench[i]->GetStar()
                << "  (" << bench[i]->GetCost() << "G)\n";
        }
    }

    output << "b1-b8: Deploy  p1-p5: Return  0: Back\n";
    output << "> ";
}