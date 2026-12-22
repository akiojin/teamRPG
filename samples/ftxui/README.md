# FTXUI サンプル

授業で紹介した TUI ライブラリ **FTXUI** の最小サンプルです。
タイトル画面を想定した「メニュー選択」と「HP ゲージ表示」を、日本語テキストで実装しています。
ゲーム本体のコードとは無関係の、独立したサンプルです。

- FTXUI 公式リポジトリ: https://github.com/ArthurSonzogni/FTXUI
- ライセンス: MIT

## 入っているもの

| ファイル | 内容 |
|---|---|
| `main.cpp` | サンプル本体（タイトル画面のメニュー＋HPゲージ） |
| `CMakeLists.txt` | サンプル用の CMake 設定 |
| （リポジトリ直下の）`vcpkg.json` | FTXUI を vcpkg の依存として宣言したもの |

## ビルド手順（vcpkg の manifest モード）

### 1. vcpkg の準備（まだ入っていない場合）

```bat
git clone https://github.com/microsoft/vcpkg.git
cd vcpkg
bootstrap-vcpkg.bat
vcpkg integrate install
```

### 2. サンプルのビルド

このフォルダ（`samples/ftxui`）で、vcpkg の toolchain ファイルを指定して CMake を実行します。

```bat
cd samples\ftxui
cmake -B build -S . -DCMAKE_TOOLCHAIN_FILE=<vcpkgを置いた場所>\scripts\buildsystems\vcpkg.cmake
cmake --build build
```

初回は FTXUI のダウンロードとビルドが自動で行われるため、少し時間がかかります。
`vcpkg.json` はリポジトリの直下にあるため、このサンプルからでも依存関係が読み取られます。

### 3. 実行

```bat
build\Debug\ftxui_sample.exe
```

（構成によっては `build\ftxui_sample.exe` の場合もあります）

Visual Studio で開きたい場合は、「フォルダーを開く」でこのフォルダ（`samples/ftxui`）を開くと、CMake プロジェクトとして扱えます。その場合も CMake の設定で vcpkg の toolchain ファイルが指定されている必要があります。

## 操作

- ↑ / ↓ : メニューの移動
- Enter : 決定（「おわる」を選ぶと終了します）

## 注意

- 日本語テキストの「表示」と「選択メニュー」は問題なく使えます。
- 名前入力のような「文字入力」（キーボードから日本語を打ち込む処理）は、Windows 環境で不具合の報告があります。使う場合は、採用する前に小さく試してください。
- `main.cpp` は UTF-8 で保存されています。Visual Studio で直接開いて編集する場合は、文字コードの設定（`/utf-8` オプションなど）に注意してください。`CMakeLists.txt` には `/utf-8` の指定を入れてあります。
