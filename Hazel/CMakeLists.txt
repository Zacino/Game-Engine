# 创建引擎库
# STATIC 表示静态库（.a / .lib）。add_library 的类型可为：STATIC、SHARED（动态库）
file(GLOB_RECURSE SOURCES
    src/Hazel/*.cpp
)

# 先找到 spdlog
find_package(spdlog REQUIRED)

add_library(Hazel  SHARED ${SOURCES})

# 对外公开 include 路径（方便 Sandbox 使用 Hazel 的头文件  target_link_libraries(... Hazel)）
target_include_directories(Hazel PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)

# 链接外部依赖（如 OpenGL、GLFW 等）
target_link_libraries(Hazel PUBLIC 
    spdlog::spdlog
)
