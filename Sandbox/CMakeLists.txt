# 构建游戏可执行文件
add_executable(Sandbox
    src/SandboxApp.cpp
    src/Sandbox2D.cpp
)

# 链接刚才的引擎库
target_link_libraries(Sandbox PRIVATE Hazel)

# 如果需要引擎头文件
target_include_directories(Sandbox PRIVATE
    ${CMAKE_SOURCE_DIR}/Hazel/src
)