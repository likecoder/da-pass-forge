cmake_minimum_required(VERSION 3.10)
project(pass-gen)

# 设置C++标准
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# 编译选项
add_compile_options(-Wall -Wextra -O2)

# 添加可执行文件
add_executable(pass-gen main.cpp)
