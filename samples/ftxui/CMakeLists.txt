cmake_minimum_required(VERSION 3.20)
project(ftxui_sample CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# vcpkg の toolchain ファイル経由で FTXUI を見つける
find_package(ftxui CONFIG REQUIRED)

add_executable(ftxui_sample main.cpp)
target_link_libraries(ftxui_sample
  PRIVATE
    ftxui::screen
    ftxui::dom
    ftxui::component
)

if(MSVC)
  # ソースファイル内の日本語文字列を UTF-8 として扱うための指定
  # （文字コードの授業で扱った内容です）
  target_compile_options(ftxui_sample PRIVATE /utf-8)
endif()
