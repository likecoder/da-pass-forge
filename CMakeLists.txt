cmake_minimum_required(VERSION 3.10)
project(pass-forge CXX)

# 设置C++标准
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# 设置编译选项
if(MSVC)
    add_compile_options(/W4 /WX)
else()
    add_compile_options(-Wall -Wextra -Wpedantic -Werror)
endif()

# 添加可执行文件
add_executable(pass-forge
    main.cpp
    password_generator.cpp
    password_generator.h
)

# 如果需要链接额外的库（例如在某些平台上可能需要链接pthread）
if(UNIX AND NOT APPLE)
    target_link_libraries(pass-forge pthread)
endif()

# 安装目标
install(TARGETS pass-forge DESTINATION bin)

# 构建类型设置
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

# 在Debug模式下添加调试信息
if(CMAKE_BUILD_TYPE STREQUAL Debug)
    if(MSVC)
        target_compile_options(pass-forge PRIVATE /Zi)
        target_link_options(pass-forge PRIVATE /DEBUG)
    else()
        target_compile_options(pass-forge PRIVATE -g)
    endif()
endif()