#include <iostream>
#include <fstream>
#include <iomanip>
#include <vector>
#include <filesystem>
#include <cstdint>

// 设置内存对齐为1字节，确保结构体与BMP文件格式严格匹配
#pragma pack(push, 1)

// BMP文件头结构体，共14字节
typedef struct {
    uint16_t bfType;      // 文件类型，必须为0x4D42("BM")
    uint32_t bfSize;      // 文件总大小（字节）
    uint16_t bfReserved1; // 保留字段，必须为0
    uint16_t bfReserved2; // 保留字段，必须为0
    uint32_t bfOffBits;   // 位图数据相对于文件头的偏移量
} BITMAPFILEHEADER;

// BMP信息头结构体，共40字节
typedef struct {
    uint32_t biSize;          // 本结构体大小（40字节）
    int32_t  biWidth;         // 图像宽度（像素）
    int32_t  biHeight;        // 图像高度（像素），负数表示图像正向存储
    uint16_t biPlanes;        // 色彩平面数，必须为1
    uint16_t biBitCount;      // 位深度，可选1、4、8、16、24、32
    uint32_t biCompression;   // 压缩方式，0=不压缩，1=RLE8，2=RLE4，3=位域
    uint32_t biSizeImage;     // 位图数据大小
    int32_t  biXPelsPerMeter; // 水平分辨率（每米像素数）
    int32_t  biYPelsPerMeter; // 垂直分辨率（每米像素数）
    uint32_t biClrUsed;       // 使用的颜色数，0表示使用全部
    uint32_t biClrImportant;  // 重要颜色数，0表示全部重要
} BITMAPINFOHEADER;

// 调色板颜色结构体
typedef struct {
    uint8_t rgbBlue;  // 蓝色分量
    uint8_t rgbGreen; // 绿色分量
    uint8_t rgbRed;   // 红色分量
    uint8_t rgbReserved; // 保留字段
} RGBQUAD;

#pragma pack(pop)

// 十六进制打印函数
void printHex(const uint8_t* data, size_t size) {
    std::cout << std::hex << std::uppercase << std::setfill('0');
    for (size_t i = 0; i < size; ++i) {
        if (i % 16 == 0) {
            std::cout << std::endl << std::setw(8) << std::setfill('0') << i << "  ";
        }
        std::cout << std::setw(2) << static_cast<int>(data[i]) << " ";
        if (i % 16 == 7) {
            std::cout << " ";
        }
        if (i % 16 == 15) {
            std::cout << " | ";
            for (size_t j = i - 15; j <= i; ++j) {
                char c = static_cast<char>(data[j]);
                std::cout << (std::isprint(c) ? c : '.');
            }
        }
    }
    std::cout << std::dec << std::endl << std::endl;
}

// 分辨率转换：每米像素数转DPI
double pixelsPerMeterToDPI(int32_t ppm) {
    const double inchesPerMeter = 39.3701;
    return ppm * inchesPerMeter / 1000.0;
}

// 计算行对齐填充字节
uint32_t calculatePaddingBytes(uint32_t width, uint16_t bitCount) {
    uint32_t rowBits = width * bitCount;
    uint32_t rowBytes = (rowBits + 7) / 8;
    return (4 - (rowBytes % 4)) % 4;
}

int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cout << "使用方法: " << argv[0] << " <BMP文件路径>" << std::endl;
        return 1;
    }

    std::string filePath = argv[1];

    // 检查文件是否存在
    if (!std::filesystem::exists(filePath)) {
        std::cerr << "错误: 文件不存在!" << std::endl;
        return 1;
    }

    // 获取实际文件大小
    uint64_t actualFileSize = std::filesystem::file_size(filePath);

    // 以二进制模式打开文件
    std::ifstream file(filePath, std::ios::binary);
    if (!file.is_open()) {
        std::cerr << "错误: 无法打开文件!" << std::endl;
        return 1;
    }

    // 读取文件头
    BITMAPFILEHEADER fileHeader;
    file.read(reinterpret_cast<char*>(&fileHeader), sizeof(BITMAPFILEHEADER));

    // 校验BM标识
    if (fileHeader.bfType != 0x4D42) {
        std::cerr << "错误: 不是有效的BMP文件!" << std::endl;
        return 1;
    }

    // 读取信息头
    BITMAPINFOHEADER infoHeader;
    file.read(reinterpret_cast<char*>(&infoHeader), sizeof(BITMAPINFOHEADER));

    // 读取前54字节用于十六进制显示
    std::vector<uint8_t> headerData(54);
    file.seekg(0);
    file.read(reinterpret_cast<char*>(headerData.data()), 54);

    // 打印解析报告
    std::cout << "==========================================" << std::endl;
    std::cout << "            BMP文件解析报告" << std::endl;
    std::cout << "==========================================" << std::endl << std::endl;

    // 1. 文件头信息
    std::cout << "[文件头信息]" << std::endl;
    std::cout << "文件标识: 0x" << std::hex << std::uppercase << fileHeader.bfType << " (" 
              << static_cast<char>(fileHeader.bfType >> 8) << static_cast<char>(fileHeader.bfType & 0xFF) << ")" << std::dec << std::endl;
    std::cout << "文件大小(记录): " << fileHeader.bfSize << " 字节" << std::endl;
    std::cout << "文件大小(实际): " << actualFileSize << " 字节" << std::endl;
    if (fileHeader.bfSize == actualFileSize) {
        std::cout << "文件完整性: 完整" << std::endl;
    } else {
        std::cout << "文件完整性: 不完整 (大小不匹配)" << std::endl;
    }
    std::cout << "数据偏移量: " << fileHeader.bfOffBits << " 字节" << std::endl << std::endl;

    // 2. 位图信息
    std::cout << "[位图信息]" << std::endl;
    std::cout << "图像宽度: " << infoHeader.biWidth << " 像素" << std::endl;
    std::cout << "图像高度: " << abs(infoHeader.biHeight) << " 像素" << std::endl;
    if (infoHeader.biHeight < 0) {
        std::cout << "存储方向: 正向存储 (从上到下)" << std::endl;
    } else {
        std::cout << "存储方向: 反向存储 (从下到上)" << std::endl;
    }
    std::cout << "位深度: " << infoHeader.biBitCount << " 位" << std::endl;
    switch (infoHeader.biBitCount) {
        case 1: std::cout << "图像类型: 单色位图" << std::endl; break;
        case 4: std::cout << "图像类型: 16色位图" << std::endl; break;
        case 8: std::cout << "图像类型: 256色位图" << std::endl; break;
        case 24: std::cout << "图像类型: 真彩色位图" << std::endl; break;
        case 32: std::cout << "图像类型: 32位带Alpha通道位图" << std::endl; break;
        default: std::cout << "图像类型: 其他格式" << std::endl; break;
    }
    std::cout << "色彩平面数: " << infoHeader.biPlanes << std::endl << std::endl;

    // 3. 压缩与分辨率
    std::cout << "[压缩与分辨率]" << std::endl;
    switch (infoHeader.biCompression) {
        case 0: std::cout << "压缩方式: 不压缩 (BI_RGB)" << std::endl; break;
        case 1: std::cout << "压缩方式: RLE8 行程编码 (BI_RLE8)" << std::endl; break;
        case 2: std::cout << "压缩方式: RLE4 行程编码 (BI_RLE4)" << std::endl; break;
        case 3: std::cout << "压缩方式: 位域掩码 (BI_BITFIELDS)" << std::endl; break;
        default: std::cout << "压缩方式: 未知 (0x" << std::hex << infoHeader.biCompression << ")" << std::dec << std::endl; break;
    }
    std::cout << "水平分辨率: " << std::fixed << std::setprecision(2) 
              << pixelsPerMeterToDPI(infoHeader.biXPelsPerMeter) << " DPI (" << infoHeader.biXPelsPerMeter << " 像素/米)" << std::endl;
    std::cout << "垂直分辨率: " << std::fixed << std::setprecision(2) 
              << pixelsPerMeterToDPI(infoHeader.biYPelsPerMeter) << " DPI (" << infoHeader.biYPelsPerMeter << " 像素/米)" << std::endl << std::endl;

    // 4. 调色板信息
    std::cout << "[调色板信息]" << std::endl;
    uint32_t colorCount = infoHeader.biClrUsed;
    if (colorCount == 0 && infoHeader.biBitCount <= 8) {
        colorCount = 1 << infoHeader.biBitCount;
    }
    std::cout << "调色板颜色总数: " << colorCount << std::endl;
    
    if (infoHeader.biBitCount <= 8 && colorCount > 0) {
        // 读取调色板前10个颜色
        std::vector<RGBQUAD> palette(std::min(colorCount, 10U));
        file.seekg(sizeof(BITMAPFILEHEADER));
        file.read(reinterpret_cast<char*>(palette.data()), palette.size() * sizeof(RGBQUAD));
        
        std::cout << "前" << palette.size() << "个调色板颜色:" << std::endl;
        for (size_t i = 0; i < palette.size(); ++i) {
            std::cout << "索引" << std::setw(3) << i << ": R=0x" << std::hex << std::setw(2) << std::setfill('0') << static_cast<int>(palette[i].rgbRed)
                      << " G=0x" << std::setw(2) << static_cast<int>(palette[i].rgbGreen)
                      << " B=0x" << std::setw(2) << static_cast<int>(palette[i].rgbBlue) << std::dec << std::setfill(' ') << std::endl;
        }
    } else {
        std::cout << "无需调色板 (真彩色或高位深度图像)" << std::endl;
    }
    std::cout << std::endl;

    // 5. 行对齐计算
    std::cout << "[行对齐信息]" << std::endl;
    uint32_t padding = calculatePaddingBytes(infoHeader.biWidth, infoHeader.biBitCount);
    uint32_t rowBytes = (infoHeader.biWidth * infoHeader.biBitCount + 7) / 8;
    std::cout << "每行有效字节数: " << rowBytes << std::endl;
    std::cout << "每行填充字节数: " << padding << std::endl;
    std::cout << "每行实际存储字节数: " << (rowBytes + padding) << std::endl << std::endl;

    // 6. 十六进制原始数据
    std::cout << "[前54字节原始数据]" << std::endl;
    printHex(headerData.data(), headerData.size());

    file.close();
    return 0;
}
