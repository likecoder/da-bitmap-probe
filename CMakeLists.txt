cmake_minimum_required(VERSION 3.10)

project(BMPParser VERSION 1.0 LANGUAGES CXX)

# 设置C++标准
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# 添加可执行文件
add_executable(bmp_parser bmp_parser.h)
add_executable(create_test_bmp create_test_bmp.cpp)

# 设置输出目录
set_target_properties(bmp_parser PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
)

set_target_properties(create_test_bmp PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
)

# 编译选项
if(MSVC)
    target_compile_options(bmp_parser PRIVATE /W4 /WX)
    target_compile_options(create_test_bmp PRIVATE /W4 /WX)
else()
    target_compile_options(bmp_parser PRIVATE -Wall -Wextra -pedantic -Werror)
    target_compile_options(create_test_bmp PRIVATE -Wall -Wextra -pedantic -Werror)
endif()