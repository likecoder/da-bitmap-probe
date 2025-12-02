# BMP解析器编译说明

本文档详细说明了如何编译BMP图片文件头信息解析器程序。

## 编译环境要求

### 1. C++编译器
需要安装以下任意一种C++编译器：

- **Microsoft Visual C++ (MSVC)**：适用于Windows系统
- **GNU Compiler Collection (GCC)**：适用于Linux/macOS系统
- **Clang**：适用于Linux/macOS系统

### 2. CMake（可选）
如果要使用CMake编译项目，需要安装CMake 3.10或更高版本。

## 编译方法

### 方法一：使用Microsoft Visual Studio（推荐Windows用户使用）

#### 步骤1：安装Microsoft Visual Studio
1. 下载Microsoft Visual Studio安装程序：https://visualstudio.microsoft.com/zh-hans/
2. 运行安装程序，选择"使用C++的桌面开发"工作负载
3. 点击"安装"按钮，等待安装完成

#### 步骤2：编译项目
1. 打开Microsoft Visual Studio
2. 点击"文件" -> "打开" -> "项目/解决方案"
3. 导航到项目根目录，选择"bmp_parser.cpp"文件
4. 点击"文件" -> "另存为" -> "项目"
5. 在弹出的对话框中，选择项目保存位置，点击"确定"
6. 点击"生成" -> "生成解决方案"
7. 编译完成后，可执行文件将生成在项目的"Debug"或"Release"目录中

### 方法二：使用MinGW-w64（适用于Windows系统）

#### 步骤1：安装MinGW-w64
1. 下载MinGW-w64安装程序：https://sourceforge.net/projects/mingw-w64/
2. 运行安装程序，选择以下配置：
   - Version: 选择最新版本
   - Architecture: x86_64（64位系统）或i686（32位系统）
   - Threads: win32
   - Exception: seh（64位系统）或dwarf（32位系统）
   - Build revision: 0
3. 点击"Next"按钮，选择安装位置（如：C:\MinGW-w64）
4. 点击"Next"按钮，等待安装完成

#### 步骤2：配置系统环境变量
1. 右键点击"此电脑" -> "属性" -> "高级系统设置" -> "环境变量"
2. 在"系统变量"中，找到"Path"变量，点击"编辑"
3. 点击"新建"按钮，添加MinGW-w64的bin目录路径（如：C:\MinGW-w64\bin）
4. 点击"确定"按钮，保存环境变量配置

#### 步骤3：编译项目
1. 打开命令提示符（CMD）或PowerShell
2. 导航到项目根目录（如：cd D:\Code\C\da\bitmap-probe\b）
3. 运行以下命令编译项目：
   ```bash
   g++ -Wall -Wextra -pedantic bmp_parser.cpp -o bmp_parser.exe
   ```
4. 编译完成后，将生成"bmp_parser.exe"可执行文件

### 方法三：使用CMake（跨平台编译）

#### 步骤1：安装CMake
1. 下载CMake安装程序：https://cmake.org/download/
2. 运行安装程序，选择"Add CMake to the system PATH for all users"或"Add CMake to the system PATH for current user"
3. 点击"Next"按钮，选择安装位置
4. 点击"Next"按钮，等待安装完成

#### 步骤2：编译项目
1. 打开命令提示符（CMD）或PowerShell
2. 导航到项目根目录（如：cd D:\Code\C\da\bitmap-probe\b）
3. 创建build目录并进入：
   ```bash
   mkdir build
   cd build
   ```
4. 运行CMake生成构建文件：
   ```bash
   cmake ..
   ```
5. 编译项目：
   ```bash
   cmake --build .
   ```
6. 编译完成后，可执行文件将生成在build目录中

### 方法四：使用Linux/macOS系统的GCC或Clang编译器

#### 步骤1：安装编译器
- **Ubuntu/Debian系统**：
  ```bash
  sudo apt update
  sudo apt install gcc g++
  ```

- **CentOS/RHEL系统**：
  ```bash
  sudo yum install gcc gcc-c++
  ```

- **macOS系统**：
  1. 安装Xcode Command Line Tools：
     ```bash
     xcode-select --install
     ```
  2. 或者安装Homebrew后再安装GCC：
     ```bash
     /bin/bash -c "$(curl -fsSL https://raw.githubusercontent.com/Homebrew/install/HEAD/install.sh)"
     brew install gcc
     ```

#### 步骤2：编译项目
1. 打开终端
2. 导航到项目根目录（如：cd ~/Code/bitmap-probe/b）
3. 运行以下命令编译项目：
   ```bash
   # 使用GCC编译器
   g++ -Wall -Wextra -pedantic bmp_parser.cpp -o bmp_parser
   
   # 或者使用Clang编译器
   clang++ -Wall -Wextra -pedantic bmp_parser.cpp -o bmp_parser
   ```
4. 编译完成后，将生成"bmp_parser"可执行文件

## 运行程序

编译完成后，运行生成的可执行文件：

### Windows系统
```bash
# 在命令提示符或PowerShell中运行
.mp_parser.exe
```

### Linux/macOS系统
```bash
# 在终端中运行
./bmp_parser
```

运行程序后，输入BMP图片文件的路径，程序将输出详细的BMP文件头信息解析报告。

## 常见问题及解决方案

### 1. 编译时提示找不到头文件
- 确保编译器安装正确
- 确保头文件路径设置正确

### 2. 编译时提示链接错误
- 确保所有源文件都已正确编译
- 确保链接器路径设置正确

### 3. 运行时提示找不到DLL文件（Windows系统）
- 确保MinGW-w64的bin目录已添加到系统环境变量
- 或者将MinGW-w64的bin目录中的相关DLL文件复制到可执行文件所在目录

### 4. 运行时提示权限不足（Linux/macOS系统）
- 为可执行文件添加执行权限：
  ```bash
  chmod +x bmp_parser
  ```

## 联系方式

如果在编译或使用过程中遇到问题，请随时联系开发者寻求帮助。
