cmake_minimum_required(VERSION 3.10)
project(bmp_parser)

# 设置C++标准
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# 添加可执行文件
add_executable(bmp_parser bmp_parser.cpp)

# 设置编译选项
if(MSVC)
    target_compile_options(bmp_parser PRIVATE /W4 /WX)
else()
    target_compile_options(bmp_parser PRIVATE -Wall -Wextra -pedantic -Werror)
endif()
