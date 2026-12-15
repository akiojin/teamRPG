#include "FloorModel.h"

int FloorModel::CurrentFloor() const
{
    return currentFloor_;
}

FloorModel::Phase FloorModel::CurrentPhase() const
{
    return phase_;
}

bool FloorModel::RecordBattleResult(bool won)
{
    if (phase_ != Phase::BossBattle)
    {
        return false;
    }

    if (!won)
    {
        phase_ = Phase::Defeated;
    }
    else if (currentFloor_ == LastFloor)
    {
        phase_ = Phase::Cleared;
    }
    else
    {
        phase_ = Phase::Shop;
    }
    return true;
}

bool FloorModel::LeaveShop()
{
    if (phase_ != Phase::Shop)
    {
        return false;
    }

    ++currentFloor_;
    phase_ = Phase::BossBattle;
    return true;
}
