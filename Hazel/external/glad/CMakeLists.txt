# Hazel/external/glad/CMakeLists.txt
add_library(glad STATIC
    src/glad.c
)

# 建立一个静态库 glad；
# 把 external/glad/include 目录 暴露给所有链接 glad 的目标；
# 所以任何 target target_link_libraries(... glad) 后就能 #include <glad/glad.h>。
target_include_directories(glad PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)
set_target_properties(glad PROPERTIES POSITION_INDEPENDENT_CODE ON)