#include "histogramwindow.h"

#include <QPaintEvent>
#include <QPainter>
#include <algorithm>
#include <cmath>

HistogramWindow::HistogramWindow(const GrayscaleHistogram &histogram,
                                 QWidget *parent)
    : QWidget(parent), histogram(histogram)
{
    setWindowFlag(Qt::Window);
    setWindowTitle(tr("灰階直方圖"));
    setMinimumSize(640, 420);
    resize(800, 500);
}

void HistogramWindow::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);

    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing, false);

    const QRect drawingArea = rect().adjusted(60, 50, -30, -55);
    painter.fillRect(drawingArea, Qt::white);

    std::uint64_t maxValue = 0;
    std::uint64_t totalPixels = 0;
    for (std::uint64_t count : histogram) {
        maxValue = std::max(maxValue, count);
        totalPixels += count;
    }

    painter.setPen(QPen(QColor(210, 210, 210), 1));
    for (int i = 0; i <= 4; ++i) {
        const int y = drawingArea.bottom()
                    - i * drawingArea.height() / 4;
        painter.drawLine(drawingArea.left(), y,
                         drawingArea.right(), y);
    }

    painter.setPen(QPen(QColor(70, 70, 70), 1));
    painter.drawRect(drawingArea);

    if (maxValue > 0) {
        const double columnWidth =
            static_cast<double>(drawingArea.width()) / histogram.size();

        painter.setBrush(QColor(55, 125, 190));
        painter.setPen(Qt::NoPen);

        for (std::size_t gray = 0; gray < histogram.size(); ++gray) {
            if (histogram[gray] == 0) {
                continue;
            }

            const int columnHeight = static_cast<int>(
                std::round(static_cast<double>(histogram[gray])
                           / static_cast<double>(maxValue)
                           * drawingArea.height()));
            const int x = static_cast<int>(
                drawingArea.left() + gray * columnWidth);
            const int nextX = static_cast<int>(
                drawingArea.left() + (gray + 1) * columnWidth);

            painter.drawRect(x,
                             drawingArea.bottom() - columnHeight,
                             std::max(1, nextX - x),
                             columnHeight);
        }
    }

    painter.setPen(Qt::black);
    painter.drawText(drawingArea.left(), 24,
                     tr("灰階直方圖（總像素：%1，最高柱：%2）")
                         .arg(totalPixels).arg(maxValue));

    painter.drawText(drawingArea.left() - 5,
                     drawingArea.bottom() + 25,
                     tr("0"));
    painter.drawText(drawingArea.center().x() - 12,
                     drawingArea.bottom() + 25,
                     tr("128"));
    painter.drawText(drawingArea.right() - 25,
                     drawingArea.bottom() + 25,
                     tr("255"));

    painter.save();
    painter.translate(18, drawingArea.center().y());
    painter.rotate(-90);
    painter.drawText(0, 0, tr("像素次數"));
    painter.restore();
}
