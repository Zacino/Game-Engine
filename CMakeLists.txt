cmake_minimum_required(VERSION 3.15)
project(GameProject)

# C++17 or higher
set(CMAKE_CXX_STANDARD 17)

# 添加子目录（分别构建引擎和游戏）
# 将子目录纳入 CMake 构建。CMake 会进入 Hazel/CMakeLists.txt、Sandbox/CMakeLists.txt 读取
add_subdirectory(Hazel)
add_subdirectory(Sandbox)