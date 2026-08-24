#pragma once

#include "Core/ImageBuffer.h"

#include <cstdint>
#include <string>

namespace ip {

class BmpParser {
public:
    BmpParser() = delete;

    static ImageBuffer loadFromFile(const std::string& path);
    static void saveToFile(const std::string& path, const ImageBuffer& image);

private:
#pragma pack(push, 1)
    struct BitmapFileHeader {
        std::uint16_t bfType;
        std::uint32_t bfSize;
        std::uint16_t bfReserved1;
        std::uint16_t bfReserved2;
        std::uint32_t bfOffBits;
    };

    struct BitmapInfoHeader {
        std::uint32_t biSize;
        std::int32_t biWidth;
        std::int32_t biHeight;
        std::uint16_t biPlanes;
        std::uint16_t biBitCount;
        std::uint32_t biCompression;
        std::uint32_t biSizeImage;
        std::int32_t biXPelsPerMeter;
        std::int32_t biYPelsPerMeter;
        std::uint32_t biClrUsed;
        std::uint32_t biClrImportant;
    };
#pragma pack(pop)

    static_assert(sizeof(BitmapFileHeader) == 14, "Unexpected BMP file header size");
    static_assert(sizeof(BitmapInfoHeader) == 40, "Unexpected BMP info header size");

    static constexpr std::uint16_t BMP_MAGIC = 0x4D42;
    static constexpr std::uint16_t SUPPORTED_BPP = 24;
    static constexpr std::uint32_t BI_RGB = 0;
    static constexpr int ROW_ALIGNMENT = 4;

    static int paddedStride(int width);
};

} // namespace ip
