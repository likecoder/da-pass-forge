cmake_minimum_required(VERSION 3.10)
project(PassForge VERSION 1.0 LANGUAGES CXX)

# 设置C++标准
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# 添加可执行文件
add_executable(passforge main.cpp)

# 链接必要的库
if(WIN32)
    # Windows平台不需要额外链接库
else()
    # Linux平台可能需要链接pthread
    find_package(Threads REQUIRED)
    target_link_libraries(passforge Threads::Threads)
endif()

# 设置安装规则
install(TARGETS passforge DESTINATION bin)
