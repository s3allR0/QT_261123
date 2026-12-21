#ifndef HISTOGRAMWINDOW_H
#define HISTOGRAMWINDOW_H

#include "imageprocessor.h"

#include <QWidget>

class HistogramWindow : public QWidget
{
    Q_OBJECT

public:
    explicit HistogramWindow(const GrayscaleHistogram &histogram,
                             QWidget *parent = nullptr);

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    GrayscaleHistogram histogram;
};

#endif // HISTOGRAMWINDOW_H
