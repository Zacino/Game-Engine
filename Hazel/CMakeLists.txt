# 创建引擎库
# STATIC 表示静态库（.a / .lib）。add_library 的类型可为：STATIC、SHARED（动态库）
file(GLOB_RECURSE SOURCES
    src/Hazel/*.cpp
    src/Platform/*.cpp
)

# 依赖库
find_package(spdlog REQUIRED) # 日志库
find_package(glfw3 REQUIRED) # glfw
find_package(glm CONFIG REQUIRED)

add_library(Hazel  SHARED ${SOURCES})

# 对外公开 include 路径（方便 Sandbox 使用 Hazel 的头文件  target_link_libraries(... Hazel)）
target_include_directories(Hazel PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)

# 引入第三方源码库（每个库一个子目录）
add_subdirectory(external/glad)
add_subdirectory(external/imgui)
add_subdirectory(external/stb_image)

# 链接外部依赖（如 OpenGL、GLFW 等）
target_link_libraries(Hazel PUBLIC 
    spdlog::spdlog
    glfw
    glad # 这表示 Hazel 库 依赖 glad，同时 glad 的头文件路径已经被设置为 PUBLIC（即对外可见）。
    imgui
    glm::glm
    stb_image
)

# 预编译头文件设置（关键）
target_precompile_headers(Hazel PRIVATE src/hzpch.h)
