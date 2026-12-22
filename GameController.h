#pragma once

#include "GameModel.h"
#include "GameView.h"
#include "FloorModel.h"
#include "FloorView.h"
#include "FloorController.h"

class GameController
{
public:
    GameController();

    void Init();
    void Update();
    void Draw();

private:
    // 仮バトル。スペースキーで必ず勝利する。
    bool RunTestBattle(int floor);

    // FloorController の visitShop として呼ばれるショップ操作。
    void VisitShop(Tower::Shop& shop,int target_floor);

    // ベンチと出撃枠を入れ替える編成操作。
    void VisitFormation(int target_floor);

    void WaitForSpace(const char* prompt);

    // ベンチに空きがあるか。合成判定はまだ入れていない。
    bool CanReceive(Tower::UnitId id) const;

    // Shop が増減した一時変数の所持金を ExpMoneyData へ反映する。
    void SyncGold(int before, int after);

    GameModel gamemodel;
    FloorModel floormodel;
    FloorView floorview;
    FloorController floorcontroller;
    GameView gameview;

    bool initialized = false;
    bool space_down = false;
};