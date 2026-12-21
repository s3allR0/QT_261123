#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QImage>
#include <QString>

class QAction;
class QLabel;
class QResizeEvent;
class QWheelEvent;
class QKeyEvent;

namespace Ui {
class MainWindow;
}

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

protected:
    void resizeEvent(QResizeEvent *event) override;
    void wheelEvent(QWheelEvent *event) override;
    void keyPressEvent(QKeyEvent *event) override;

private:
    void openImage();
    void closeImage();
    void saveImage();
    void saveImageAs();
    void updateImagePreview();
    void rotateImage();
    void flipImage(bool horizontal, bool vertical);
    void resizeImage();
    void showHistogram();
    void zoomPreviewIn();
    void zoomPreviewOut();
    void resetPreviewZoom();

    Ui::MainWindow *ui;
    QLabel *imageLabel;
    QAction *closeAction;
    QImage currentImage;
    QString currentImagePath;
    int previewZoomPercent = 100;
};

#endif // MAINWINDOW_H
