#!/bin/bash

echo "=========================================="
echo "BMP解析器项目结构验证脚本"
echo "=========================================="

# 检查项目文件是否存在
echo "检查项目文件..."

required_files=("bmp_parser.h" "create_test_bmp.cpp" "CMakeLists.txt" "build.bat" "README.md" "USAGE.md" "LICENSE" "INSTALL.md" "PROJECT_OVERVIEW.md")

for file in "${required_files[@]}"; do
    if [ -f "$file" ]; then
        echo "✓ $file 存在"
    else
        echo "✗ $file 不存在"
        exit 1
    fi
done

echo ""
echo "=========================================="
echo "项目文件检查完成！"
echo "=========================================="
echo ""

# 显示项目结构
echo "项目结构："
echo ""
ls -la

echo ""
echo "=========================================="
echo "项目结构验证成功！"
echo "=========================================="
echo ""
echo "下一步："
echo "1. 安装C++编译器和CMake（参考INSTALL.md）"
echo "2. 运行 build.bat 编译项目"
echo "3. 使用 bin\bmp_parser.exe <BMP文件路径> 运行解析器"
echo ""
echo "有关详细使用说明，请参考 README.md 和 USAGE.md"