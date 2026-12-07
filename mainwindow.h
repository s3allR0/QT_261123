#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QImage>
#include <QString>

class QAction;
class QLabel;
class QResizeEvent;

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

private:
    void openImage();
    void closeImage();
    void saveImage();
    void saveImageAs();
    void updateImagePreview();

    Ui::MainWindow *ui;
    QLabel *imageLabel;
    QAction *closeAction;
    QImage currentImage;
    QString currentImagePath;
};
#endif // MAINWINDOW_H
