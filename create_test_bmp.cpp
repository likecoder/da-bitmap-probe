#include <iostream>
#include <fstream>
#include <cstdint>

#pragma pack(push, 1)

struct BMPFileHeader {
    uint16_t bfType;
    uint32_t bfSize;
    uint16_t bfReserved1;
    uint16_t bfReserved2;
    uint32_t bfOffBits;
};

struct BMPInfoHeader {
    uint32_t biSize;
    int32_t biWidth;
    int32_t biHeight;
    uint16_t biPlanes;
    uint16_t biBitCount;
    uint32_t biCompression;
    uint32_t biSizeImage;
    int32_t biXPelsPerMeter;
    int32_t biYPelsPerMeter;
    uint32_t biClrUsed;
    uint32_t biClrImportant;
};

struct RGBQuad {
    uint8_t rgbBlue;
    uint8_t rgbGreen;
    uint8_t rgbRed;
    uint8_t rgbReserved;
};

#pragma pack(pop)

int main() {
    // 创建示例BMP文件
    std::ofstream file("test.bmp", std::ios::binary);
    
    if (!file.is_open()) {
        std::cerr << "无法创建文件" << std::endl;
        return 1;
    }
    
    // 文件头
    BMPFileHeader fileHeader;
    fileHeader.bfType = 0x4D42; // 'BM'
    fileHeader.bfSize = 1078 + 320 * 240; // 1078字节头 + 320x240像素数据
    fileHeader.bfReserved1 = 0;
    fileHeader.bfReserved2 = 0;
    fileHeader.bfOffBits = 1078; // 14字节文件头 + 40字节信息头 + 256*4字节调色板
    
    // 信息头
    BMPInfoHeader infoHeader;
    infoHeader.biSize = 40;
    infoHeader.biWidth = 320;
    infoHeader.biHeight = 240;
    infoHeader.biPlanes = 1;
    infoHeader.biBitCount = 8; // 256色
    infoHeader.biCompression = 0; // 不压缩
    infoHeader.biSizeImage = 320 * 240;
    infoHeader.biXPelsPerMeter = 3780; // 96 DPI
    infoHeader.biYPelsPerMeter = 3780; // 96 DPI
    infoHeader.biClrUsed = 256;
    infoHeader.biClrImportant = 256;
    
    // 调色板
    RGBQuad palette[256];
    for (int i = 0; i < 256; ++i) {
        palette[i].rgbBlue = i;
        palette[i].rgbGreen = i;
        palette[i].rgbRed = i;
        palette[i].rgbReserved = 0;
    }
    
    // 写入文件头
    file.write(reinterpret_cast<char*>(&fileHeader), sizeof(BMPFileHeader));
    
    // 写入信息头
    file.write(reinterpret_cast<char*>(&infoHeader), sizeof(BMPInfoHeader));
    
    // 写入调色板
    file.write(reinterpret_cast<char*>(palette), sizeof(palette));
    
    // 写入像素数据（简单的渐变）
    for (int y = 0; y < 240; ++y) {
        for (int x = 0; x < 320; ++x) {
            uint8_t pixel = (x + y) % 256;
            file.write(reinterpret_cast<char*>(&pixel), 1);
        }
    }
    
    file.close();
    std::cout << "示例BMP文件创建成功: test.bmp" << std::endl;
    
    return 0;
}