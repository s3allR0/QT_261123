#include "imageprocessor.h"

#include <QtGlobal>

GrayscaleHistogram ImageProcessor::calculateGrayscaleHistogram(const QImage &image)
{
    GrayscaleHistogram histogram{};

    if (image.isNull()) {
        return histogram;
    }

    for (int y = 0; y < image.height(); ++y) {
        for (int x = 0; x < image.width(); ++x) {
            const QRgb pixel = image.pixel(x, y);
            const int gray = qGray(qRed(pixel), qGreen(pixel), qBlue(pixel));
            ++histogram[gray];
        }
    }

    return histogram;
}
