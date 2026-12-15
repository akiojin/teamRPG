#pragma once
class FloorModel
{
public:
    enum class Phase
    {
        BossBattle,
        Shop,
        Cleared,
        Defeated
    };

    static constexpr int LastFloor = 10;

    int CurrentFloor() const;
    Phase CurrentPhase() const;
    bool RecordBattleResult(bool won);
    bool LeaveShop();

private:
    int currentFloor_ = 1;
    Phase phase_ = Phase::BossBattle;
};

