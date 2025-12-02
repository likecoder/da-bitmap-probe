# 编译环境安装指南

## 所需工具

要编译和运行这个BMP解析器项目，您需要安装以下工具：

### 1. C++编译器
推荐使用以下编译器之一：
- **Visual Studio**（Windows）
- **MinGW**（Windows）
- **GCC**（Linux/macOS）
- **Clang**（macOS）

### 2. CMake（可选但推荐）
用于生成构建文件，支持跨平台编译。

## 安装步骤

### Windows系统

#### 方法一：安装Visual Studio
1. 下载Visual Studio Community版：
   https://visualstudio.microsoft.com/zh-hans/free-developer-offers/

2. 安装时选择"使用C++的桌面开发"工作负载

3. 安装完成后，打开"x64 Native Tools Command Prompt for VS"

4. 进入项目目录，运行：
   ```bash
   build.bat
   ```

#### 方法二：安装MinGW
1. 下载MinGW-w64：
   https://sourceforge.net/projects/mingw-w64/files/

2. 选择适合您系统的版本（推荐x86_64-posix-seh）

3. 安装并将MinGW的bin目录添加到系统PATH环境变量

4. 打开命令提示符，进入项目目录，运行：
   ```bash
   mkdir build
   cd build
   cmake .. -G "MinGW Makefiles"
   mingw32-make
   ```

### Linux系统

#### 安装GCC和CMake
```bash
sudo apt update
sudo apt install build-essential cmake
```

#### 编译项目
```bash
mkdir build
cd build
cmake ..
make
```

### macOS系统

#### 安装Xcode命令行工具
```bash
xcode-select --install
```

#### 安装CMake
```bash
brew install cmake
```

#### 编译项目
```bash
mkdir build
cd build
cmake ..
make
```

## 验证安装

安装完成后，运行以下命令验证：

### 验证编译器
```bash
g++ --version
# 或者
clang++ --version
```

### 验证CMake
```bash
cmake --version
```

## 常见问题

### 1. 找不到编译器
- 确保编译器已正确安装
- 检查是否添加到系统PATH环境变量
- 尝试重启命令提示符

### 2. CMake配置失败
- 确保CMake版本符合要求（至少3.10）
- 检查项目目录结构是否正确
- 尝试清理构建目录后重新配置

### 3. 编译失败
- 检查代码是否有语法错误
- 确保所有依赖文件都存在
- 查看错误信息并根据提示解决

## 下一步

安装完成后，返回项目目录，运行：
```bash
build.bat
```

或者手动编译：
```bash
mkdir build
cd build
cmake ..
cmake --build .
```

然后运行解析器：
```bash
bin\bmp_parser.exe <BMP文件路径>
```