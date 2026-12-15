// teamRPG.cpp : このファイルには 'main' 関数が含まれています。プログラム実行の開始と終了がそこで行われます。
//

#include "FloorController.h"
#include "Shop.h"

#include <Windows.h>
#include <iostream>
#include <stdexcept>

int main()
{
    FloorModel model;
    FloorView view;
    FloorController floor(model, view);
    Tower::UnitPool pool;
    Tower::Shop shop(pool, 0);

    // Temporary keyboard input for testing battle and shop transitions.
    const HANDLE consoleInput = GetStdHandle(STD_INPUT_HANDLE);
    auto waitForSpace = [consoleInput, spaceDown = false](const char* prompt) mutable
    {
        std::cout << prompt << std::endl;

        INPUT_RECORD input{};
        DWORD eventsRead = 0;
        while (ReadConsoleInputW(consoleInput, &input, 1, &eventsRead))
        {
            if (input.EventType != KEY_EVENT || input.Event.KeyEvent.wVirtualKeyCode != VK_SPACE)
            {
                continue;
            }

            const bool wasDown = spaceDown;
            spaceDown = input.Event.KeyEvent.bKeyDown != FALSE;
            if (spaceDown && !wasDown)
            {
                return;
            }
        }

        throw std::runtime_error("Could not read console input.");
    };

    const auto runTestBattle = [&waitForSpace](int)
    {
        waitForSpace("[Test] Press Space to win this battle.");
        return true;
    };
    const auto visitTestShop = [&waitForSpace](Tower::Shop&)
    {
        waitForSpace("[Test] Press Space to leave the shop.");
    };

    try
    {
        const auto result = floor.Run(shop, runTestBattle, visitTestShop, std::cout);
        return result == FloorModel::Phase::Cleared ? 0 : 1;
    }
    catch (const std::runtime_error& error)
    {
        std::cerr << error.what() << '\n';
        return 1;
    }
}

// プログラムの実行: Ctrl + F5 または [デバッグ] > [デバッグなしで開始] メニュー
// プログラムのデバッグ: F5 または [デバッグ] > [デバッグの開始] メニュー

// 作業を開始するためのヒント: 
//    1. ソリューション エクスプローラー ウィンドウを使用してファイルを追加/管理します 
//   2. チーム エクスプローラー ウィンドウを使用してソース管理に接続します
//   3. 出力ウィンドウを使用して、ビルド出力とその他のメッセージを表示します
//   4. エラー一覧ウィンドウを使用してエラーを表示します
//   5. [プロジェクト] > [新しい項目の追加] と移動して新しいコード ファイルを作成するか、[プロジェクト] > [既存の項目の追加] と移動して既存のコード ファイルをプロジェクトに追加します
//   6. 後ほどこのプロジェクトを再び開く場合、[ファイル] > [開く] > [プロジェクト] と移動して .sln ファイルを選択します
// ihugvkjnb
