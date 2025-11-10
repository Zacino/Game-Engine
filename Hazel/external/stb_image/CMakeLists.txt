# 这个子目录的 CMakeLists
add_library(stb_image STATIC
    stb_image.cpp
)

# 让别的 target 能通过 #include "stb_image.h" 找到头文件
target_include_directories(stb_image
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}
)
