cmake_minimum_required(VERSION 3.10)

# 项目名称
project(pass-forge)

# 设置C++标准
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# 编译选项
if(MSVC)
    add_compile_options(/W3 /O2)
else()
    add_compile_options(-Wall -Wextra -Wpedantic -O2)
endif()

# 可执行文件
add_executable(pass-forge main.cpp)

# 安装规则
install(TARGETS pass-forge DESTINATION bin)
