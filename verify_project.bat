@echo off
echo ==========================================
echo BMP解析器项目结构验证脚本
echo ===========================================

REM 检查项目文件是否存在
echo 检查项目文件...

set "required_files=bmp_parser.h create_test_bmp.cpp CMakeLists.txt build.bat README.md USAGE.md LICENSE INSTALL.md PROJECT_OVERVIEW.md"

for %%f in (%required_files%) do (
    if exist "%%f" (
        echo ✓ %%f 存在
    ) else (
        echo ✗ %%f 不存在
        pause
        exit /b 1
    )
)

echo.
echo ==========================================
echo 项目文件检查完成！
echo ===========================================
echo.

REM 显示项目结构
echo 项目结构：
echo.
dir /b

echo.
echo ==========================================
echo 项目结构验证成功！
echo ===========================================
echo.
echo 下一步：
echo 1. 安装C++编译器和CMake（参考INSTALL.md）
echo 2. 运行 build.bat 编译项目
echo 3. 使用 bin\bmp_parser.exe ^<BMP文件路径^> 运行解析器
echo.
echo 有关详细使用说明，请参考 README.md 和 USAGE.md

pause