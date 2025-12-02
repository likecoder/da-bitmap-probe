cmake_minimum_required(VERSION 3.10)

# 设置项目名称和版本
project(BMPParser VERSION 1.0)

# 设置C++标准
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# 添加可执行文件
add_executable(bmp_parser bmp_parser.cpp)

# 设置编译选项
if(MSVC)
    # MSVC编译器选项
    target_compile_options(bmp_parser PRIVATE /W4)
else()
    # GCC或Clang编译器选项
    target_compile_options(bmp_parser PRIVATE -Wall -Wextra -pedantic)
endif()
