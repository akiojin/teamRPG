#include "FloorController.h"
#include "Shop.h"

FloorController::FloorController(FloorModel& model, const FloorView& view)
    : model_(model), view_(view)
{
}

void FloorController::ShowCurrentFloor(std::ostream& output) const
{
    view_.ShowCurrentFloor(output, model_.CurrentFloor(), FloorModel::LastFloor);
}

bool FloorController::RecordBattleResult(bool won, std::ostream& output)
{ 
    const bool recorded = model_.RecordBattleResult(won);
    if (recorded && model_.CurrentPhase() == FloorModel::Phase::Cleared)
    {
        view_.ShowClear(output, FloorModel::LastFloor);
    }
    return recorded;
}

bool FloorController::LeaveShop(std::ostream& output)
{
    const bool advanced = model_.LeaveShop();
    if (advanced)
    {
        ShowCurrentFloor(output);
    }
    return advanced;
}

FloorModel::Phase FloorController::Run(
    Tower::Shop& shop,
    const std::function<bool(int)>& runBattle,
    const std::function<void(Tower::Shop&)>& visitShop,
    std::ostream& output)
{
    using Phase = FloorModel::Phase;

    if (model_.CurrentPhase() == Phase::BossBattle)
    {
        ShowCurrentFloor(output);
    }

    while (true)
    {
        switch (model_.CurrentPhase())
        {
        case Phase::BossBattle:
            RecordBattleResult(runBattle(model_.CurrentFloor()), output);
            break;
        case Phase::Shop:
            shop.Open(model_.CurrentFloor());
            view_.ShowShop(output, shop.GetOddsFloor());
            visitShop(shop);
            LeaveShop(output);
            break;
        case Phase::Cleared:
            return Phase::Cleared;
        case Phase::Defeated:
            return Phase::Defeated;
        }
    }
}
