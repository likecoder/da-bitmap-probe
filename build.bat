@echo off
echo ========================================
echo BMP解析器构建脚本
echo ========================================

REM 检查是否已安装CMake
cmake --version >nul 2>&1
if %errorlevel% neq 0 (
    echo 错误: 未找到CMake，请先安装CMake
    pause
    exit /b 1
)

REM 创建构建目录
if not exist build (
    echo 创建构建目录...
    mkdir build
)

REM 进入构建目录
cd build

REM 生成构建文件
echo 生成构建文件...
cmake ..

if %errorlevel% neq 0 (
    echo 错误: CMake配置失败
    pause
    exit /b 1
)

REM 编译项目
echo 编译项目...
cmake --build . --config Release

if %errorlevel% neq 0 (
    echo 错误: 编译失败
    pause
    exit /b 1
)

echo 编译成功！
echo.

REM 运行测试程序创建示例BMP文件
echo 创建示例BMP文件...
if exist bin\Release\create_test_bmp.exe (
    bin\Release\create_test_bmp.exe
) else (
    bin\create_test_bmp.exe
)

if %errorlevel% neq 0 (
    echo 警告: 创建示例BMP文件失败
)

REM 提示运行解析器
echo.
echo ========================================
echo 使用方法:
echo ========================================
echo 运行BMP解析器: bin\bmp_parser.exe <BMP文件路径>
echo 示例: bin\bmp_parser.exe test.bmp
echo.
echo 要测试解析器，可以使用刚创建的test.bmp文件
echo ========================================

pause