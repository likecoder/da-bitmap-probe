#include <iostream>
#include <fstream>
#include <iomanip>
#include <cstdint>
#include <vector>

// 使用编译器指令控制内存对齐，确保结构体与BMP文件格式严格匹配
#pragma pack(push, 1)

// BMP文件头结构体（14字节）
struct BMPFileHeader {
    uint16_t bfType;        // 文件类型，必须为BM（0x4D42）
    uint32_t bfSize;        // 文件大小（字节）
    uint16_t bfReserved1;  // 保留字段，必须为0
    uint16_t bfReserved2;  // 保留字段，必须为0
    uint32_t bfOffBits;     // 从文件头到像素数据的偏移量（字节）
};

// BMP信息头结构体（40字节）
struct BMPInfoHeader {
    uint32_t biSize;          // 信息头大小（字节），必须为40
    int32_t  biWidth;         // 图像宽度（像素）
    int32_t  biHeight;        // 图像高度（像素），负数表示图像从上到下存储
    uint16_t biPlanes;        // 颜色平面数，必须为1
    uint16_t biBitCount;      // 每个像素的位数，常见值：1、4、8、16、24、32
    uint32_t biCompression;   // 压缩方式，0：不压缩，1：RLE8，2：RLE4，3：BITFIELDS
    uint32_t biSizeImage;     // 像素数据大小（字节），不压缩时可设为0
    int32_t  biXPelsPerMeter; // 水平分辨率（像素/米）
    int32_t  biYPelsPerMeter; // 垂直分辨率（像素/米）
    uint32_t biClrUsed;       // 实际使用的颜色数，0表示使用所有颜色
    uint32_t biClrImportant;  // 重要颜色数，0表示所有颜色都重要
};

// BMP调色板颜色结构体（4字节）
struct BMPColor {
    uint8_t blue;     // 蓝色分量
    uint8_t green;    // 绿色分量
    uint8_t red;      // 红色分量
    uint8_t reserved; // 保留字段，通常为0
};

#pragma pack(pop)

// 函数声明
bool parseBMPFile(const std::string& filename);
void printFileHeader(const BMPFileHeader& header);
void printInfoHeader(const BMPInfoHeader& header);
void printCompressionType(uint32_t compression);
void printBitDepthInfo(uint16_t bitCount);
void printResolution(int32_t xPels, int32_t yPels);
void printPalette(const std::vector<BMPColor>& palette, uint32_t clrUsed);
void calculateRowAlignment(uint16_t bitCount, int32_t width, uint32_t& rowSize, uint32_t& padding);
void printHexData(const std::vector<uint8_t>& data, size_t bytesPerLine = 16);

int main() {
    std::string filename;
    std::cout << "请输入BMP图片文件路径：";
    std::getline(std::cin, filename);
    
    if (parseBMPFile(filename)) {
        std::cout << "\nBMP文件解析完成！" << std::endl;
    } else {
        std::cout << "\nBMP文件解析失败！" << std::endl;
    }
    
    return 0;
}

bool parseBMPFile(const std::string& filename) {
    // 打开二进制文件
    std::ifstream file(filename, std::ios::binary | std::ios::ate);
    
    if (!file.is_open()) {
        std::cerr << "错误：无法打开文件 " << filename << std::endl;
        return false;
    }
    
    // 获取文件实际大小
    size_t fileActualSize = file.tellg();
    file.seekg(0, std::ios::beg);
    
    // 读取文件头
    BMPFileHeader fileHeader;
    file.read(reinterpret_cast<char*>(&fileHeader), sizeof(BMPFileHeader));
    
    // 校验文件类型是否为BM
    if (fileHeader.bfType != 0x4D42) {
        std::cerr << "错误：不是有效的BMP文件（缺少BM标识）" << std::endl;
        file.close();
        return false;
    }
    
    // 对比文件大小
    if (fileHeader.bfSize != fileActualSize) {
        std::cerr << "警告：文件大小不匹配！" << std::endl;
        std::cerr << "文件头中记录的大小：" << fileHeader.bfSize << " 字节" << std::endl;
        std::cerr << "文件实际物理大小：" << fileActualSize << " 字节" << std::endl;
    }
    
    // 读取信息头
    BMPInfoHeader infoHeader;
    file.read(reinterpret_cast<char*>(&infoHeader), sizeof(BMPInfoHeader));
    
    // 读取前54字节的原始数据用于十六进制显示
    std::vector<uint8_t> hexData(54);
    file.seekg(0, std::ios::beg);
    file.read(reinterpret_cast<char*>(hexData.data()), 54);
    
    // 读取调色板（如果有）
    std::vector<BMPColor> palette;
    if (infoHeader.biBitCount <= 8) {
        uint32_t clrCount = (infoHeader.biClrUsed != 0) ? infoHeader.biClrUsed : (1 << infoHeader.biBitCount);
        palette.resize(clrCount);
        file.seekg(sizeof(BMPFileHeader) + sizeof(BMPInfoHeader), std::ios::beg);
        file.read(reinterpret_cast<char*>(palette.data()), clrCount * sizeof(BMPColor));
    }
    
    // 输出解析结果
    std::cout << "\n=========================================" << std::endl;
    std::cout << "           BMP文件头信息解析器          " << std::endl;
    std::cout << "=========================================" << std::endl;
    
    printFileHeader(fileHeader);
    printInfoHeader(infoHeader);
    printCompressionType(infoHeader.biCompression);
    printBitDepthInfo(infoHeader.biBitCount);
    printResolution(infoHeader.biXPelsPerMeter, infoHeader.biYPelsPerMeter);
    
    // 计算行对齐和填充字节
    uint32_t rowSize, padding;
    calculateRowAlignment(infoHeader.biBitCount, infoHeader.biWidth, rowSize, padding);
    std::cout << "\n行对齐信息：" << std::endl;
    std::cout << "  每像素位数：" << infoHeader.biBitCount << " 位" << std::endl;
    std::cout << "  图像宽度：" << infoHeader.biWidth << " 像素" << std::endl;
    std::cout << "  每行有效字节数：" << (infoHeader.biWidth * infoHeader.biBitCount + 7) / 8 << " 字节" << std::endl;
    std::cout << "  每行实际存储字节数（4字节对齐）：" << rowSize << " 字节" << std::endl;
    std::cout << "  每行填充字节数：" << padding << " 字节" << std::endl;
    
    // 显示调色板信息（如果有）
    if (!palette.empty()) {
        printPalette(palette, infoHeader.biClrUsed);
    }
    
    // 显示前54字节的十六进制原始数据
    std::cout << "\n=========================================" << std::endl;
    std::cout << "          文件头区域原始十六进制数据        " << std::endl;
    std::cout << "=========================================" << std::endl;
    printHexData(hexData);
    
    file.close();
    return true;
}

void printFileHeader(const BMPFileHeader& header) {
    std::cout << "\n[文件头信息]" << std::endl;
    std::cout << "  文件类型：0x" << std::hex << std::setw(4) << std::setfill('0') << header.bfType 
              << " (" << ((header.bfType == 0x4D42) ? "BM - 有效BMP文件" : "无效文件类型") << ")" << std::dec << std::endl;
    std::cout << "  文件大小：" << header.bfSize << " 字节" << std::endl;
    std::cout << "  保留字段1：0x" << std::hex << std::setw(4) << std::setfill('0') << header.bfReserved1 << std::dec << std::endl;
    std::cout << "  保留字段2：0x" << std::hex << std::setw(4) << std::setfill('0') << header.bfReserved2 << std::dec << std::endl;
    std::cout << "  像素数据偏移量：" << header.bfOffBits << " 字节" << std::endl;
}

void printInfoHeader(const BMPInfoHeader& header) {
    std::cout << "\n[信息头信息]" << std::endl;
    std::cout << "  信息头大小：" << header.biSize << " 字节" << std::endl;
    std::cout << "  图像宽度：" << header.biWidth << " 像素" << std::endl;
    std::cout << "  图像高度：" << header.biHeight << " 像素" 
              << " (" << ((header.biHeight > 0) ? "图像从下到上存储" : "图像从上到下存储") << ")" << std::endl;
    std::cout << "  颜色平面数：" << header.biPlanes << " (必须为1)" << std::endl;
    std::cout << "  每像素位数：" << header.biBitCount << " 位" << std::endl;
    std::cout << "  压缩方式：0x" << std::hex << std::setw(8) << std::setfill('0') << header.biCompression << std::dec << std::endl;
    std::cout << "  像素数据大小：" << header.biSizeImage << " 字节" << std::endl;
    std::cout << "  水平分辨率：" << header.biXPelsPerMeter << " 像素/米" << std::endl;
    std::cout << "  垂直分辨率：" << header.biYPelsPerMeter << " 像素/米" << std::endl;
    std::cout << "  实际使用颜色数：" << ((header.biClrUsed != 0) ? header.biClrUsed : (1 << header.biBitCount)) << std::endl;
    std::cout << "  重要颜色数：" << header.biClrImportant << std::endl;
}

void printCompressionType(uint32_t compression) {
    std::cout << "\n[压缩方式详解]" << std::endl;
    switch (compression) {
        case 0:
            std::cout << "  不压缩（BI_RGB）" << std::endl;
            break;
        case 1:
            std::cout << "  RLE8压缩（BI_RLE8）- 8位索引图像使用的行程编码" << std::endl;
            break;
        case 2:
            std::cout << "  RLE4压缩（BI_RLE4）- 4位索引图像使用的行程编码" << std::endl;
            break;
        case 3:
            std::cout << "  位域掩码（BI_BITFIELDS）- 16位或32位图像使用的位域压缩" << std::endl;
            break;
        default:
            std::cout << "  未知压缩方式（0x" << std::hex << compression << std::dec << "）" << std::endl;
            break;
    }
}

void printBitDepthInfo(uint16_t bitCount) {
    std::cout << "\n[位深度详解]" << std::endl;
    switch (bitCount) {
        case 1:
            std::cout << "  1位深度 - 单色图像（黑白），最多2种颜色" << std::endl;
            break;
        case 4:
            std::cout << "  4位深度 - 16色图像，最多16种颜色" << std::endl;
            break;
        case 8:
            std::cout << "  8位深度 - 256色图像，最多256种颜色" << std::endl;
            break;
        case 16:
            std::cout << "  16位深度 - 高彩色图像，最多65536种颜色" << std::endl;
            break;
        case 24:
            std::cout << "  24位深度 - 真彩色图像，最多约1677万种颜色" << std::endl;
            break;
        case 32:
            std::cout << "  32位深度 - 增强型真彩色图像（包含Alpha通道），最多约1677万种颜色" << std::endl;
            break;
        default:
            std::cout << "  未知位深度（" << bitCount << "位）" << std::endl;
            break;
    }
}

void printResolution(int32_t xPels, int32_t yPels) {
    std::cout << "\n[分辨率信息]" << std::endl;
    std::cout << "  水平分辨率：" << xPels << " 像素/米 = " << std::fixed << std::setprecision(2) << (xPels * 0.0254) << " DPI" << std::endl;
    std::cout << "  垂直分辨率：" << yPels << " 像素/米 = " << std::fixed << std::setprecision(2) << (yPels * 0.0254) << " DPI" << std::endl;
}

void printPalette(const std::vector<BMPColor>& palette, uint32_t clrUsed) {
    std::cout << "\n[调色板信息]" << std::endl;
    uint32_t clrCount = (clrUsed != 0) ? clrUsed : palette.size();
    std::cout << "  调色板颜色总数：" << clrCount << std::endl;
    
    // 打印前16个颜色（如果有更多的话）
    uint32_t printCount = std::min(clrCount, 16U);
    std::cout << "  前" << printCount << "个颜色的RGB分量：" << std::endl;
    
    for (uint32_t i = 0; i < printCount; ++i) {
        std::cout << "    索引" << std::setw(3) << std::setfill('0') << i << ": "
                  << "R=" << std::setw(3) << std::setfill(' ') << static_cast<int>(palette[i].red) << ", "
                  << "G=" << std::setw(3) << std::setfill(' ') << static_cast<int>(palette[i].green) << ", "
                  << "B=" << std::setw(3) << std::setfill(' ') << static_cast<int>(palette[i].blue) << std::endl;
    }
    
    if (clrCount > 16) {
        std::cout << "    ... 还有 " << (clrCount - 16) << " 个颜色未显示" << std::endl;
    }
}

void calculateRowAlignment(uint16_t bitCount, int32_t width, uint32_t& rowSize, uint32_t& padding) {
    // 计算每行有效字节数
    uint32_t effectiveSize = (width * bitCount + 7) / 8;
    // 计算4字节对齐的行大小
    rowSize = (effectiveSize + 3) / 4 * 4;
    // 计算填充字节数
    padding = rowSize - effectiveSize;
}

void printHexData(const std::vector<uint8_t>& data, size_t bytesPerLine) {
    for (size_t i = 0; i < data.size(); i += bytesPerLine) {
        // 打印地址偏移
        std::cout << std::hex << std::setw(8) << std::setfill('0') << i << "  ";
        
        // 打印十六进制数据
        size_t end = std::min(i + bytesPerLine, data.size());
        for (size_t j = i; j < end; ++j) {
            std::cout << std::hex << std::setw(2) << std::setfill('0') << static_cast<int>(data[j]) << " ";
        }
        
        // 打印ASCII字符（可打印字符显示，不可打印字符显示为.）
        std::cout << " | ";
        for (size_t j = i; j < end; ++j) {
            if (data[j] >= 32 && data[j] <= 126) {
                std::cout << static_cast<char>(data[j]);
            } else {
                std::cout << ".";
            }
        }
        
        std::cout << std::endl;
    }
}
