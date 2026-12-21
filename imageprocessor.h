#ifndef IMAGEPROCESSOR_H
#define IMAGEPROCESSOR_H

#include <QImage>
#include <array>
#include <cstdint>

using GrayscaleHistogram = std::array<std::uint64_t, 256>; 

class ImageProcessor
{
public:
    static GrayscaleHistogram calculateGrayscaleHistogram(const QImage &image);
};

#endif // IMAGEPROCESSOR_H
