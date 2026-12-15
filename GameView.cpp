#include "GameView.h"

#include "PlayerFactory.h"

#include <ostream>

void GameView::Draw(const GameModel& model, std::ostream& output) const
{
    output << "Gold: " << model.GetExpMoneyData().GetMoney()
        << "  Bench: " << model.GetBench().size() << "/8"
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
        << "G)  L: Lock  0: Leave\n";
    output << "> ";
}