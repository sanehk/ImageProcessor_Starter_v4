#include "Core/BmpParser.h"

#include "Core/Exceptions.h"

#include <cstring>
#include <fstream>
#include <limits>
#include <vector>

namespace ip {

int BmpParser::paddedStride(int width) {
    const int rawStride = width * ImageBuffer::CHANNELS;
    const int remainder = rawStride % ROW_ALIGNMENT;
    return remainder == 0 ? rawStride : rawStride + ROW_ALIGNMENT - remainder;
}

ImageBuffer BmpParser::loadFromFile(const std::string& path) {
    std::ifstream file(path, std::ios::binary);
    if (!file) {
        throw BmpParseError("Cannot open file for reading: " + path);
    }

    BitmapFileHeader fileHeader{};
    file.read(reinterpret_cast<char*>(&fileHeader), sizeof(fileHeader));
    if (!file || fileHeader.bfType != BMP_MAGIC) {
        throw BmpParseError("Invalid BMP file header: " + path);
    }

    BitmapInfoHeader infoHeader{};
    file.read(reinterpret_cast<char*>(&infoHeader), sizeof(infoHeader));
    if (!file || infoHeader.biSize < sizeof(BitmapInfoHeader)) {
        throw BmpParseError("Invalid BMP information header: " + path);
    }
    if (infoHeader.biPlanes != 1) {
        throw BmpParseError("Invalid BMP plane count: " + std::to_string(infoHeader.biPlanes));
    }
    if (infoHeader.biBitCount != SUPPORTED_BPP) {
        throw BmpParseError(
            "Unsupported bit depth: " + std::to_string(infoHeader.biBitCount) +
            " (only 24-bit BMP is supported)");
    }
    if (infoHeader.biCompression != BI_RGB) {
        throw BmpParseError("Compressed BMP is not supported");
    }
    if (infoHeader.biWidth <= 0 ||
        infoHeader.biHeight == 0 ||
        infoHeader.biHeight == std::numeric_limits<std::int32_t>::min()) {
        throw BmpParseError("Invalid BMP dimensions");
    }

    const int width = infoHeader.biWidth;
    const bool isTopDown = infoHeader.biHeight < 0;
    const int height = isTopDown ? -infoHeader.biHeight : infoHeader.biHeight;
    ImageBuffer image(width, height);

    file.seekg(fileHeader.bfOffBits, std::ios::beg);
    if (!file) {
        throw BmpParseError("Cannot seek to BMP pixel data");
    }

    const int stride = paddedStride(width);
    std::vector<std::uint8_t> rowBuffer(static_cast<std::size_t>(stride));
    for (int row = 0; row < height; ++row) {
        file.read(reinterpret_cast<char*>(rowBuffer.data()), stride);
        if (!file) {
            throw BmpParseError(
                "Unexpected end of file at pixel row " + std::to_string(row));
        }

        const int destinationY = isTopDown ? row : height - 1 - row;
        std::memcpy(image.rowPtr(destinationY), rowBuffer.data(), image.rowStride());
    }

    return image;
}

void BmpParser::saveToFile(const std::string& path, const ImageBuffer& image) {
    if (image.empty()) {
        throw BmpParseError("Cannot save an empty image: " + path);
    }

    std::ofstream file(path, std::ios::binary | std::ios::trunc);
    if (!file) {
        throw BmpParseError("Cannot open file for writing: " + path);
    }

    const int stride = paddedStride(image.width());
    const std::uint32_t pixelDataSize =
        static_cast<std::uint32_t>(stride) * static_cast<std::uint32_t>(image.height());

    BitmapFileHeader fileHeader{};
    fileHeader.bfType = BMP_MAGIC;
    fileHeader.bfOffBits = sizeof(BitmapFileHeader) + sizeof(BitmapInfoHeader);
    fileHeader.bfSize = fileHeader.bfOffBits + pixelDataSize;

    BitmapInfoHeader infoHeader{};
    infoHeader.biSize = sizeof(BitmapInfoHeader);
    infoHeader.biWidth = image.width();
    infoHeader.biHeight = image.height();
    infoHeader.biPlanes = 1;
    infoHeader.biBitCount = SUPPORTED_BPP;
    infoHeader.biCompression = BI_RGB;
    infoHeader.biSizeImage = pixelDataSize;

    file.write(reinterpret_cast<const char*>(&fileHeader), sizeof(fileHeader));
    file.write(reinterpret_cast<const char*>(&infoHeader), sizeof(infoHeader));

    std::vector<std::uint8_t> rowBuffer(static_cast<std::size_t>(stride), 0);
    for (int row = 0; row < image.height(); ++row) {
        const int sourceY = image.height() - 1 - row;
        std::memcpy(rowBuffer.data(), image.rowPtr(sourceY), image.rowStride());
        file.write(reinterpret_cast<const char*>(rowBuffer.data()), stride);
    }

    if (!file) {
        throw BmpParseError("Failed to write BMP data: " + path);
    }
}

} // namespace ip
