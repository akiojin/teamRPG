// FTXUI 最小サンプル：タイトル画面（メニュー選択 ＋ HPゲージ）
//
// このファイルの目的：
//   - FTXUI がビルド・実行できることの確認
//   - 日本語テキストの「表示」と「選択メニュー」の動作確認
// ゲーム本体のコードとは無関係の、独立したサンプルです。

#include <string>
#include <vector>

#include "ftxui/component/component.hpp"          // Menu, Renderer, MenuOption
#include "ftxui/component/screen_interactive.hpp" // ScreenInteractive
#include "ftxui/dom/elements.hpp"                 // text, gauge, border など

using namespace ftxui;

int main() {
  auto screen = ScreenInteractive::TerminalOutput();

  // タイトル画面のメニュー項目
  std::vector<std::string> entries = {
      "はじめから",
      "つづきから",
      "おわる",
  };
  int selected = 0;
  std::string message = "メニューを えらんでください";

  MenuOption option;
  option.on_enter = [&] {
    if (selected == 2) {
      screen.Exit();  // 「おわる」で終了
    } else {
      message = "「" + entries[selected] + "」が えらばれました";
    }
  };
  auto menu = Menu(&entries, &selected, option);

  // HP ゲージ表示用のダミー値
  const int hp_max = 50;
  int hp = 37;

  auto component = Renderer(menu, [&] {
    return vbox({
               text("ゆうしゃの ぼうけん") | bold | center,
               separator(),
               hbox({
                   text("HP "),
                   gauge(static_cast<float>(hp) / hp_max) | flex |
                       color(Color::Green),
                   text(" " + std::to_string(hp) + "/" +
                        std::to_string(hp_max)),
               }),
               separator(),
               menu->Render(),
               separator(),
               text(message) | center,
               text("↑↓: いどう   Enter: けってい") | dim | center,
           }) |
           border | size(WIDTH, LESS_THAN, 56) | center;
  });

  screen.Loop(component);
  return 0;
}
