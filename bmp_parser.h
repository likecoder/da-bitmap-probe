#pragma once

#include <iostream>
#include <fstream>
#include <iomanip>
#include <vector>
#include <cstdint>
#include <algorithm>

// 编译器指令控制内存对齐
#pragma pack(push, 1)

// BMP文件头结构体 (14字节)
struct BMPFileHeader {
    uint16_t bfType;          // 文件类型标识，必须为'BM'
    uint32_t bfSize;          // 文件大小，以字节为单位
    uint16_t bfReserved1;     // 保留字段，必须为0
    uint16_t bfReserved2;     // 保留字段，必须为0
    uint32_t bfOffBits;       // 位图数据相对于文件头的偏移量
};

// BMP信息头结构体 (40字节)
struct BMPInfoHeader {
    uint32_t biSize;          // 信息头大小，必须为40
    int32_t  biWidth;         // 图像宽度，以像素为单位
    int32_t  biHeight;        // 图像高度，以像素为单位
    uint16_t biPlanes;        // 位面数，必须为1
    uint16_t biBitCount;      // 每个像素的位数 (1, 4, 8, 16, 24, 32)
    uint32_t biCompression;   // 压缩方式
    uint32_t biSizeImage;     // 位图数据大小，以字节为单位
    int32_t  biXPelsPerMeter; // 水平分辨率，每米像素数
    int32_t  biYPelsPerMeter; // 垂直分辨率，每米像素数
    uint32_t biClrUsed;       // 实际使用的颜色数
    uint32_t biClrImportant;  // 重要颜色数
};

// 调色板项结构体 (4字节)
struct RGBQuad {
    uint8_t rgbBlue;    // 蓝色分量
    uint8_t rgbGreen;   // 绿色分量
    uint8_t rgbRed;     // 红色分量
    uint8_t rgbReserved;// 保留字段，必须为0
};

#pragma pack(pop)

// 压缩方式枚举
enum CompressionType {
    BI_RGB = 0,          // 不压缩
    BI_RLE8 = 1,         // 8位RLE压缩
    BI_RLE4 = 2,         // 4位RLE压缩
    BI_BITFIELDS = 3,    // 位域压缩
    BI_JPEG = 4,         // JPEG压缩
    BI_PNG = 5           // PNG压缩
};

// BMP解析器类
class BMPParser {
private:
    std::ifstream file;
    BMPFileHeader fileHeader;
    BMPInfoHeader infoHeader;
    std::vector<RGBQuad> palette;
    std::vector<uint8_t> rawData;
    bool isInitialized = false;

    // 读取文件头
    bool readFileHeader() {
        if (!file.is_open()) return false;
        file.seekg(0);
        file.read(reinterpret_cast<char*>(&fileHeader), sizeof(BMPFileHeader));
        
        // 检查文件类型是否为BM
        if (fileHeader.bfType != 0x4D42) { // 'BM'的十六进制表示
            std::cerr << "错误: 不是有效的BMP文件（文件标识不是BM）" << std::endl;
            return false;
        }
        
        return true;
    }

    // 读取信息头
    bool readInfoHeader() {
        if (!file.is_open()) return false;
        file.read(reinterpret_cast<char*>(&infoHeader), sizeof(BMPInfoHeader));
        
        // 检查信息头大小是否为40
        if (infoHeader.biSize != 40) {
            std::cerr << "错误: 不支持的BMP格式（信息头大小不是40字节）" << std::endl;
            return false;
        }
        
        return true;
    }

    // 读取调色板
    bool readPalette() {
        if (!file.is_open()) return false;
        
        // 对于8位及以下深度的图像，需要读取调色板
        if (infoHeader.biBitCount <= 8) {
            uint32_t paletteSize = (infoHeader.biClrUsed == 0) ? 
                (1 << infoHeader.biBitCount) : infoHeader.biClrUsed;
            
            palette.resize(paletteSize);
            file.read(reinterpret_cast<char*>(palette.data()), paletteSize * sizeof(RGBQuad));
        }
        
        return true;
    }

    // 读取原始数据用于十六进制查看
    bool readRawData() {
        if (!file.is_open()) return false;
        
        // 读取前54个字节（文件头+信息头）
        rawData.resize(54);
        file.seekg(0);
        file.read(reinterpret_cast<char*>(rawData.data()), 54);
        
        return true;
    }

public:
    // 构造函数
    BMPParser(const std::string& filename) {
        file.open(filename, std::ios::binary | std::ios::ate);
        
        if (!file.is_open()) {
            std::cerr << "错误: 无法打开文件: " << filename << std::endl;
            return;
        }
        
        // 检查文件完整性
        std::streampos fileSize = file.tellg();
        file.seekg(0);
        
        if (!readFileHeader()) return;
        
        // 验证文件大小
        if (fileSize != fileHeader.bfSize) {
            std::cerr << "警告: 文件大小不匹配（实际大小: " << fileSize << ", 记录大小: " << fileHeader.bfSize << "）" << std::endl;
        }
        
        if (!readInfoHeader()) return;
        if (!readPalette()) return;
        if (!readRawData()) return;
        
        isInitialized = true;
    }

    // 析构函数
    ~BMPParser() {
        if (file.is_open()) {
            file.close();
        }
    }

    // 检查是否初始化成功
    bool isValid() const {
        return isInitialized;
    }

    // 打印文件头信息
    void printFileHeaderInfo() const {
        if (!isValid()) return;
        
        std::cout << "=== BMP文件头信息 ===" << std::endl;
        std::cout << "文件标识: 0x" << std::hex << std::setw(4) << std::setfill('0') << fileHeader.bfType << std::dec;
        std::cout << " (" << static_cast<char>(fileHeader.bfType >> 8) << static_cast<char>(fileHeader.bfType & 0xFF) << ")" << std::endl;
        std::cout << "文件大小: " << fileHeader.bfSize << " 字节" << std::endl;
        std::cout << "位图数据偏移: " << fileHeader.bfOffBits << " 字节" << std::endl;
        std::cout << std::endl;
    }

    // 打印信息头信息
    void printInfoHeaderInfo() const {
        if (!isValid()) return;
        
        std::cout << "=== BMP信息头信息 ===" << std::endl;
        std::cout << "图像宽度: " << infoHeader.biWidth << " 像素" << std::endl;
        std::cout << "图像高度: " << infoHeader.biHeight << " 像素";
        
        // 处理负数高度
        if (infoHeader.biHeight < 0) {
            std::cout << " (正向存储，从上到下)" << std::endl;
        } else {
            std::cout << " (反向存储，从下到上)" << std::endl;
        }
        
        // 位深度信息
        std::cout << "位深度: " << infoHeader.biBitCount << " 位" << std::endl;
        
        switch (infoHeader.biBitCount) {
            case 1: std::cout << "图像类型: 单色图" << std::endl; break;
            case 4: std::cout << "图像类型: 16色图" << std::endl; break;
            case 8: std::cout << "图像类型: 256色图" << std::endl; break;
            case 16: std::cout << "图像类型: 高彩色图" << std::endl; break;
            case 24: std::cout << "图像类型: 真彩色图" << std::endl; break;
            case 32: std::cout << "图像类型: 带Alpha通道的真彩色图" << std::endl; break;
            default: std::cout << "图像类型: 未知" << std::endl; break;
        }
        
        // 压缩方式
        std::cout << "压缩方式: 0x" << std::hex << infoHeader.biCompression << std::dec;
        switch (infoHeader.biCompression) {
            case BI_RGB: std::cout << " (不压缩)" << std::endl; break;
            case BI_RLE8: std::cout << " (8位RLE压缩)" << std::endl; break;
            case BI_RLE4: std::cout << " (4位RLE压缩)" << std::endl; break;
            case BI_BITFIELDS: std::cout << " (位域压缩)" << std::endl; break;
            case BI_JPEG: std::cout << " (JPEG压缩)" << std::endl; break;
            case BI_PNG: std::cout << " (PNG压缩)" << std::endl; break;
            default: std::cout << " (未知压缩方式)" << std::endl; break;
        }
        
        // 分辨率转换为DPI
        double dpiX = infoHeader.biXPelsPerMeter * 0.0254;
        double dpiY = infoHeader.biYPelsPerMeter * 0.0254;
        std::cout << "水平分辨率: " << std::fixed << std::setprecision(1) << dpiX << " DPI" << std::endl;
        std::cout << "垂直分辨率: " << std::fixed << std::setprecision(1) << dpiY << " DPI" << std::endl;
        
        std::cout << std::endl;
    }

    // 打印调色板信息
    void printPaletteInfo() const {
        if (!isValid()) return;
        
        if (infoHeader.biBitCount > 8) {
            std::cout << "=== 调色板信息 ===" << std::endl;
            std::cout << "注意: 24位及以上深度图像没有调色板" << std::endl;
            std::cout << std::endl;
            return;
        }
        
        std::cout << "=== 调色板信息 ===" << std::endl;
        std::cout << "调色板大小: " << palette.size() << " 种颜色" << std::endl;
        std::cout << "实际使用颜色数: " << infoHeader.biClrUsed << std::endl;
        
        // 打印前16种颜色
        size_t displayCount = std::min(palette.size(), static_cast<size_t>(16));
        std::cout << "前" << displayCount << "种颜色: " << std::endl;
        
        for (size_t i = 0; i < displayCount; ++i) {
            std::cout << "索引 " << std::setw(3) << i << ": ";
            std::cout << "R=" << static_cast<int>(palette[i].rgbRed) << ", ";
            std::cout << "G=" << static_cast<int>(palette[i].rgbGreen) << ", ";
            std::cout << "B=" << static_cast<int>(palette[i].rgbBlue) << std::endl;
        }
        
        std::cout << std::endl;
    }

    // 打印行对齐信息
    void printRowAlignmentInfo() const {
        if (!isValid()) return;
        
        std::cout << "=== 行对齐信息 ===" << std::endl;
        
        // 计算每行有效字节数
        uint32_t bitsPerPixel = infoHeader.biBitCount;
        uint32_t pixelsPerRow = std::abs(infoHeader.biWidth);
        uint32_t effectiveBytesPerRow = (pixelsPerRow * bitsPerPixel + 7) / 8;
        
        // 计算填充字节数（必须是4的倍数）
        uint32_t paddingBytesPerRow = (4 - (effectiveBytesPerRow % 4)) % 4;
        uint32_t totalBytesPerRow = effectiveBytesPerRow + paddingBytesPerRow;
        
        std::cout << "每行有效字节数: " << effectiveBytesPerRow << " 字节" << std::endl;
        std::cout << "每行填充字节数: " << paddingBytesPerRow << " 字节" << std::endl;
        std::cout << "每行总字节数: " << totalBytesPerRow << " 字节" << std::endl;
        
        // 计算总行数和总数据大小
        uint32_t totalRows = std::abs(infoHeader.biHeight);
        uint32_t totalDataSize = totalRows * totalBytesPerRow;
        std::cout << "总行数: " << totalRows << std::endl;
        std::cout << "总数据大小: " << totalDataSize << " 字节" << std::endl;
        
        std::cout << std::endl;
    }

    // 打印原始数据的十六进制表示
    void printRawDataHex() const {
        if (!isValid()) return;
        
        std::cout << "=== 原始数据十六进制表示（前54字节） ===" << std::endl;
        
        // 打印地址
        std::cout << "地址:  00 01 02 03 04 05 06 07 08 09 0A 0B 0C 0D 0E 0F" << std::endl;
        std::cout << "-------------------------------------------------------" << std::endl;
        
        // 按16字节一行打印
        for (size_t i = 0; i < rawData.size(); i += 16) {
            // 打印地址
            std::cout << std::hex << std::setw(4) << std::setfill('0') << i << std::dec << ":  ";
            
            // 打印十六进制数据
            for (size_t j = 0; j < 16 && i + j < rawData.size(); ++j) {
                std::cout << std::hex << std::setw(2) << std::setfill('0') << 
                    static_cast<int>(rawData[i + j]) << " ";
            }
            
            // 对齐到固定宽度
            if (i + 16 > rawData.size()) {
                size_t missing = 16 - (rawData.size() % 16);
                for (size_t j = 0; j < missing; ++j) {
                    std::cout << "   ";
                }
            }
            
            // 打印ASCII表示
            std::cout << "| ";
            for (size_t j = 0; j < 16 && i + j < rawData.size(); ++j) {
                uint8_t byte = rawData[i + j];
                if (byte >= 32 && byte <= 126) {
                    std::cout << static_cast<char>(byte);
                } else {
                    std::cout << '.';
                }
            }
            
            std::cout << std::endl;
        }
        
        std::cout << std::endl;
    }

    // 打印完整报告
    void printFullReport() const {
        if (!isValid()) return;
        
        printFileHeaderInfo();
        printInfoHeaderInfo();
        printPaletteInfo();
        printRowAlignmentInfo();
        printRawDataHex();
    }
};

// 主函数示例
int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cerr << "用法: " << argv[0] << " <BMP文件路径>" << std::endl;
        return 1;
    }
    
    BMPParser parser(argv[1]);
    
    if (!parser.isValid()) {
        std::cerr << "无法解析BMP文件" << std::endl;
        return 1;
    }
    
    parser.printFullReport();
    
    return 0;
}