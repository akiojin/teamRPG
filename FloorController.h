#pragma once

#include "FloorModel.h"
#include "FloorView.h"

#include <functional>

namespace Tower
{
    class Shop;
}

class FloorController
{
public:
    FloorController(FloorModel& model, const FloorView& view);

    void ShowCurrentFloor(std::ostream& output) const;
    bool RecordBattleResult(bool won, std::ostream& output);
    bool LeaveShop(std::ostream& output);

    // The game supplies the battle and shop interactions. The loop returns on defeat or clear.
    FloorModel::Phase Run(
        Tower::Shop& shop,
        const std::function<bool(int)>& runBattle,
        const std::function<void(Tower::Shop&)>& visitShop,
        std::ostream& output);

private:
    FloorModel& model_;
    const FloorView& view_;
};
