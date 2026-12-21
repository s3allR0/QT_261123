#include "mainwindow.h"

#include "histogramwindow.h"
#include "imageprocessor.h"
#include "ui_ui_mainwindow.h"

#include <QAction>
#include <QCheckBox>
#include <QDialog>
#include <QDialogButtonBox>
#include <QFileDialog>
#include <QHBoxLayout>
#include <QImageReader>
#include <QIcon>
#include <QKeySequence>
#include <QKeyEvent>
#include <QWheelEvent>
#include <QLabel>
#include <QMenu>
#include <QResizeEvent>
#include <QScrollArea>
#include <QSlider>
#include <QSpinBox>
#include <QStatusBar>
#include <QStyle>
#include <QToolBar>
#include <QVBoxLayout>
#include <QPixmap>
#include <QTransform>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), ui(new Ui::MainWindow), imageLabel(new QLabel)
{
    ui->setupUi(this);
    setWindowTitle(tr("影像處理工具"));
    setWindowIcon(QIcon(QStringLiteral(":/images/editor.png")));

    imageLabel->setObjectName(QStringLiteral("imagePreview"));
    imageLabel->setAlignment(Qt::AlignCenter);
    imageLabel->setMinimumSize(0, 0);
    imageLabel->setText(tr("請從「檔案」選單開啟影像"));
    auto *scrollArea = new QScrollArea(ui->centralwidget);
    scrollArea->setObjectName(QStringLiteral("imageWorkspace"));
    scrollArea->setAlignment(Qt::AlignCenter);
    scrollArea->setWidgetResizable(false);
    scrollArea->setWidget(imageLabel);
    auto *layout = new QVBoxLayout(ui->centralwidget);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->addWidget(scrollArea);

    auto *openAction = new QAction(QIcon(QStringLiteral(":/images/open.png")),
                                   tr("開啟影像..."), this);
    openAction->setShortcut(QKeySequence::Open);
    openAction->setStatusTip(tr("開啟影像"));

    closeAction = new QAction(style()->standardIcon(QStyle::SP_DialogCloseButton),
                              tr("關閉影像"), this);
    closeAction->setShortcut(QKeySequence(QStringLiteral("Ctrl+W")));
    closeAction->setStatusTip(tr("關閉目前影像"));
    closeAction->setEnabled(false);

    auto *saveAction = new QAction(QIcon(QStringLiteral(":/images/save.png")),
                                   tr("儲存"), this);
    saveAction->setShortcut(QKeySequence::Save);
    saveAction->setStatusTip(tr("儲存影像"));

    auto *saveAsAction = new QAction(QIcon(QStringLiteral(":/images/asave.png")),
                                     tr("另存新檔..."), this);
    saveAsAction->setShortcut(QKeySequence::SaveAs);
    saveAsAction->setStatusTip(tr("另存影像"));

    auto *exitAction = new QAction(style()->standardIcon(QStyle::SP_DialogCloseButton),
                                   tr("結束"), this);
    exitAction->setShortcut(QKeySequence::Quit);

    auto *fileMenu = ui->menubar->addMenu(tr("檔案(&F)"));
    fileMenu->addAction(openAction);
    fileMenu->addAction(closeAction);
    fileMenu->addAction(saveAction);
    fileMenu->addAction(saveAsAction);
    fileMenu->addSeparator();
    fileMenu->addAction(exitAction);
    connect(exitAction, &QAction::triggered, this, &QWidget::close);
    connect(openAction, &QAction::triggered, this, &MainWindow::openImage);
    connect(closeAction, &QAction::triggered, this, &MainWindow::closeImage);
    connect(saveAction, &QAction::triggered, this, &MainWindow::saveImage);
    connect(saveAsAction, &QAction::triggered, this, &MainWindow::saveImageAs);

    auto *editMenu = ui->menubar->addMenu(tr("編輯(&E)"));
    auto *undoAction = new QAction(QIcon(QStringLiteral(":/images/undo.png")),
                                   tr("復原"), this);
    undoAction->setShortcut(QKeySequence::Undo);
    auto *redoAction = new QAction(style()->standardIcon(QStyle::SP_ArrowForward),
                                   tr("重做"), this);
    redoAction->setShortcut(QKeySequence::Redo);
    auto *cutAction = new QAction(QIcon(QStringLiteral(":/images/cut.png")),
                                  tr("剪下"), this);
    cutAction->setShortcut(QKeySequence::Cut);
    auto *copyAction = new QAction(QIcon(QStringLiteral(":/images/copy.png")),
                                   tr("複製"), this);
    copyAction->setShortcut(QKeySequence::Copy);
    auto *pasteAction = new QAction(QIcon(QStringLiteral(":/images/paste.png")),
                                    tr("貼上"), this);
    pasteAction->setShortcut(QKeySequence::Paste);
    auto *findAction = new QAction(QIcon(QStringLiteral(":/images/find.png")),
                                   tr("尋找..."), this);
    findAction->setShortcut(QKeySequence::Find);
    editMenu->addAction(undoAction);
    editMenu->addAction(redoAction);
    editMenu->addSeparator();
    editMenu->addAction(cutAction);
    editMenu->addAction(copyAction);
    editMenu->addAction(pasteAction);
    editMenu->addSeparator();
    editMenu->addAction(findAction);

    auto *toolBar = addToolBar(tr("主要工具列"));
    toolBar->setObjectName(QStringLiteral("mainToolBar"));
    toolBar->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
    toolBar->addAction(openAction);
    toolBar->addAction(saveAction);
    toolBar->addSeparator();
    toolBar->addAction(undoAction);
    toolBar->addAction(redoAction);
    toolBar->addSeparator();
    toolBar->addAction(cutAction);
    toolBar->addAction(copyAction);
    toolBar->addAction(pasteAction);

    auto *imageMenu = ui->menubar->addMenu(tr("影像(&I)"));
    auto *resizeAction = imageMenu->addAction(tr("調整大小..."));
    resizeAction->setShortcut(QKeySequence(QStringLiteral("Ctrl+Shift+R")));
    auto *rotateAction = imageMenu->addAction(tr("任意角度旋轉..."));
    rotateAction->setShortcut(QKeySequence(QStringLiteral("Ctrl+R")));
    imageMenu->addSeparator();
    auto *flipHorizontalAction = imageMenu->addAction(tr("水平翻轉"));
    flipHorizontalAction->setShortcut(QKeySequence(QStringLiteral("Ctrl+H")));
    auto *flipVerticalAction = imageMenu->addAction(tr("垂直翻轉"));
    flipVerticalAction->setShortcut(QKeySequence(QStringLiteral("Ctrl+J")));
    auto *mirrorBothAction = imageMenu->addAction(tr("雙向鏡射"));
    mirrorBothAction->setShortcut(QKeySequence(QStringLiteral("Ctrl+Shift+B")));
    imageMenu->addSeparator();
    auto *histogramAction = imageMenu->addAction(tr("顯示灰階直方圖"));
    imageMenu->addSeparator();
    auto *zoomInAction = imageMenu->addAction(tr("放大預覽"));
    zoomInAction->setShortcuts({QKeySequence::ZoomIn});
    auto *zoomOutAction = imageMenu->addAction(tr("縮小預覽"));
    zoomOutAction->setShortcuts({QKeySequence::ZoomOut,
                                QKeySequence(QStringLiteral("-"))});
    auto *resetZoomAction = imageMenu->addAction(tr("重設預覽縮放"));
    resetZoomAction->setShortcut(QKeySequence(QStringLiteral("Ctrl+0")));

    const QList<QAction *> placeholderActions = {
        undoAction, redoAction, cutAction, copyAction, pasteAction, findAction
    };
    for (QAction *action : placeholderActions) {
        connect(action, &QAction::triggered, this, [this, action] {
            statusBar()->showMessage(tr("%1：尚未實作").arg(action->text()), 3000);
        });
    }

    connect(rotateAction, &QAction::triggered, this, &MainWindow::rotateImage);
    connect(flipHorizontalAction, &QAction::triggered, this, [this] {
        flipImage(true, false);
    });
    connect(flipVerticalAction, &QAction::triggered, this, [this] {
        flipImage(false, true);
    });
    connect(mirrorBothAction, &QAction::triggered, this, [this] {
        flipImage(true, true);
    });
    connect(histogramAction, &QAction::triggered,
            this, &MainWindow::showHistogram);
    connect(resizeAction, &QAction::triggered,
            this, &MainWindow::resizeImage);
    connect(zoomInAction, &QAction::triggered,
            this, &MainWindow::zoomPreviewIn);
    connect(zoomOutAction, &QAction::triggered,
            this, &MainWindow::zoomPreviewOut);
    connect(resetZoomAction, &QAction::triggered,
            this, &MainWindow::resetPreviewZoom);

    statusBar()->showMessage(tr("就緒"));
}

void MainWindow::openImage()
{
    const QString filePath = QFileDialog::getOpenFileName(
        this, tr("開啟影像"), QString(),
        tr("影像 (*.png *.jpg *.jpeg *.bmp)"));
    if (filePath.isEmpty()) {
        return;
    }

    QImageReader reader(filePath);
    reader.setAutoTransform(true);
    const QImage loadedImage = reader.read();
    if (loadedImage.isNull()) {
        statusBar()->showMessage(tr("無法載入影像：%1").arg(reader.errorString()), 5000);
        return;
    }

    currentImage = loadedImage;
    previewZoomPercent = 100;
    currentImagePath = filePath;
    closeAction->setEnabled(true);
    imageLabel->setText(QString());
    updateImagePreview();
    statusBar()->showMessage(tr("已載入：%1").arg(filePath), 5000);
}

void MainWindow::closeImage()
{
    if (currentImage.isNull()) {
        return;
    }

    currentImage = QImage();
    currentImagePath.clear();
    previewZoomPercent = 100;
    imageLabel->clear();
    imageLabel->setText(tr("請從「檔案」選單開啟影像"));
    closeAction->setEnabled(false);
    statusBar()->showMessage(tr("已關閉影像"), 3000);
}

void MainWindow::resizeEvent(QResizeEvent *event)
{
    QMainWindow::resizeEvent(event);
    updateImagePreview();
}

void MainWindow::updateImagePreview()
{
    if (currentImage.isNull()) {
        return;
    }

    auto *scrollArea = findChild<QScrollArea *>(QStringLiteral("imageWorkspace"));
    if (!scrollArea || scrollArea->viewport()->size().isEmpty()) {
        return;
    }

    const QImage fitImage = currentImage.scaled(
        scrollArea->viewport()->size(),
        Qt::KeepAspectRatio,
        Qt::SmoothTransformation);

    const QSize previewSize(
        qMax(1, fitImage.width() * previewZoomPercent / 100),
        qMax(1, fitImage.height() * previewZoomPercent / 100));
    const QImage scaledImage = currentImage.scaled(
        previewSize,
        Qt::KeepAspectRatio,
        Qt::SmoothTransformation);

    imageLabel->setFixedSize(scaledImage.size());
    imageLabel->setPixmap(QPixmap::fromImage(scaledImage));
}

void MainWindow::saveImage()
{
    if (currentImage.isNull()) {
        statusBar()->showMessage(tr("目前沒有可儲存的影像"), 3000);
        return;
    }
    if (currentImagePath.isEmpty()) {
        saveImageAs();
        return;
    }
    if (!currentImage.save(currentImagePath)) {
        statusBar()->showMessage(tr("影像儲存失敗"), 5000);
        return;
    }
    statusBar()->showMessage(tr("已儲存：%1").arg(currentImagePath), 3000);
}

void MainWindow::saveImageAs()
{
    if (currentImage.isNull()) {
        statusBar()->showMessage(tr("請先開啟影像再儲存"), 3000);
        return;
    }

    const QString filePath = QFileDialog::getSaveFileName(
        this, tr("影像另存新檔"), currentImagePath,
        tr("PNG 影像 (*.png);;JPEG 影像 (*.jpg *.jpeg);;BMP 影像 (*.bmp)"));
    if (filePath.isEmpty()) {
        return;
    }
    if (!currentImage.save(filePath)) {
        statusBar()->showMessage(tr("影像儲存失敗"), 5000);
        return;
    }

    currentImagePath = filePath;
    statusBar()->showMessage(tr("已另存：%1").arg(filePath), 3000);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::rotateImage()
{
    if (currentImage.isNull()) {
        statusBar()->showMessage(tr("請先開啟影像再進行旋轉"), 3000);
        return;
    }

    QDialog dialog(this);
    dialog.setWindowTitle(tr("任意角度旋轉"));
    dialog.resize(520, 420);

    auto *layout = new QVBoxLayout(&dialog);
    auto *previewLabel = new QLabel(&dialog);
    previewLabel->setAlignment(Qt::AlignCenter);
    previewLabel->setMinimumSize(480, 320);

    auto *controlsLayout = new QHBoxLayout;
    auto *angleLabel = new QLabel(tr("角度：0.0°"), &dialog);
    angleLabel->setMinimumWidth(110);
    auto *slider = new QSlider(Qt::Horizontal, &dialog);
    slider->setRange(-1800, 1800);
    slider->setValue(0);
    slider->setTickPosition(QSlider::TicksBelow);
    slider->setTickInterval(450);
    controlsLayout->addWidget(angleLabel);
    controlsLayout->addWidget(slider);

    auto *buttonBox = new QDialogButtonBox(
        QDialogButtonBox::Ok | QDialogButtonBox::Cancel, &dialog);
    layout->addWidget(previewLabel);
    layout->addLayout(controlsLayout);
    layout->addWidget(buttonBox);

    const QImage originalImage = currentImage;
    QImage rotatedImage = originalImage;

    auto updateRotationPreview = [this, &dialog, previewLabel, angleLabel, &rotatedImage, &originalImage](double angle) {
        angleLabel->setText(tr("角度：%1°").arg(angle, 0, 'f', 1));
        rotatedImage = originalImage.transformed(QTransform().rotate(angle),
                                                 Qt::SmoothTransformation);
        const QImage preview = rotatedImage.scaled(previewLabel->size(),
                                                   Qt::KeepAspectRatio,
                                                   Qt::SmoothTransformation);
        previewLabel->setPixmap(QPixmap::fromImage(preview));
    };

    updateRotationPreview(0.0);
    connect(slider, &QSlider::valueChanged, &dialog, [&updateRotationPreview](int value) {
        updateRotationPreview(value / 10.0);
    });
    connect(buttonBox, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    connect(buttonBox, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);

    if (dialog.exec() == QDialog::Accepted) {
        currentImage = rotatedImage;
        updateImagePreview();
        statusBar()->showMessage(tr("影像旋轉完成"), 3000);
    }
}

void MainWindow::flipImage(bool horizontal, bool vertical)
{
    if (currentImage.isNull()) {
        statusBar()->showMessage(tr("請先開啟影像再進行翻轉"), 3000);
        return;
    }

    Qt::Orientations orientations;
    if (horizontal) {
        orientations |= Qt::Horizontal;
    }
    if (vertical) {
        orientations |= Qt::Vertical;
    }
    currentImage = currentImage.flipped(orientations);
    updateImagePreview();

    if (horizontal && vertical) {
        statusBar()->showMessage(tr("已進行雙向鏡射"), 3000);
    } else if (horizontal) {
        statusBar()->showMessage(tr("已進行水平翻轉"), 3000);
    } else {
        statusBar()->showMessage(tr("已進行垂直翻轉"), 3000);
    }
}

void MainWindow::showHistogram()
{
    if (currentImage.isNull()) {
        statusBar()->showMessage(tr("請先開啟影像再顯示直方圖"), 3000);
        return;
    }

    const GrayscaleHistogram histogram =
        ImageProcessor::calculateGrayscaleHistogram(currentImage);

    auto *histogramWindow = new HistogramWindow(histogram);
    histogramWindow->setAttribute(Qt::WA_DeleteOnClose);
    histogramWindow->show();
    histogramWindow->raise();
    histogramWindow->activateWindow();

    statusBar()->showMessage(tr("已顯示灰階直方圖"), 3000);
}

void MainWindow::resizeImage()
{
    if (currentImage.isNull()) {
        statusBar()->showMessage(tr("請先開啟影像再調整大小"), 3000);
        return;
    }

    QDialog dialog(this);
    dialog.setWindowTitle(tr("調整圖片大小"));
    dialog.resize(520, 420);

    auto *layout = new QVBoxLayout(&dialog);
    auto *previewLabel = new QLabel(&dialog);
    previewLabel->setAlignment(Qt::AlignCenter);
    previewLabel->setMinimumSize(480, 320);

    auto *controlsLayout = new QHBoxLayout;
    auto *widthSpin = new QSpinBox(&dialog);
    auto *heightSpin = new QSpinBox(&dialog);
    widthSpin->setRange(1, 100000);
    heightSpin->setRange(1, 100000);
    widthSpin->setValue(currentImage.width());
    heightSpin->setValue(currentImage.height());

    controlsLayout->addWidget(new QLabel(tr("寬度："), &dialog));
    controlsLayout->addWidget(widthSpin);
    controlsLayout->addWidget(new QLabel(tr("高度："), &dialog));
    controlsLayout->addWidget(heightSpin);

    auto *keepAspect = new QCheckBox(tr("保持長寬比"), &dialog);
    keepAspect->setChecked(true);
    controlsLayout->addWidget(keepAspect);

    auto *buttonBox = new QDialogButtonBox(
        QDialogButtonBox::Ok | QDialogButtonBox::Cancel, &dialog);
    layout->addWidget(previewLabel);
    layout->addLayout(controlsLayout);
    layout->addWidget(buttonBox);

    const QImage originalImage = currentImage;
    const double aspectRatio =
        static_cast<double>(originalImage.width()) / originalImage.height();

    auto updatePreview = [previewLabel, &dialog, &originalImage](int width, int height) {
        if (width <= 0 || height <= 0) {
            return;
        }

        const QImage resized = originalImage.scaled(
            width, height, Qt::IgnoreAspectRatio, Qt::SmoothTransformation);
        const QImage preview = resized.scaled(
            previewLabel->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation);
        previewLabel->setPixmap(QPixmap::fromImage(preview));
        dialog.setWindowTitle(tr("調整圖片大小 - %1 × %2")
                                  .arg(width).arg(height));
    };

    connect(widthSpin, QOverload<int>::of(&QSpinBox::valueChanged),
            &dialog, [=, &dialog](int width) {
        if (keepAspect->isChecked()) {
            heightSpin->blockSignals(true);
            heightSpin->setValue(qMax(1, qRound(width / aspectRatio)));
            heightSpin->blockSignals(false);
        }
        updatePreview(width, heightSpin->value());
    });

    connect(heightSpin, QOverload<int>::of(&QSpinBox::valueChanged),
            &dialog, [=, &dialog](int height) {
        if (keepAspect->isChecked()) {
            widthSpin->blockSignals(true);
            widthSpin->setValue(qMax(1, qRound(height * aspectRatio)));
            widthSpin->blockSignals(false);
        }
        updatePreview(widthSpin->value(), height);
    });

    connect(buttonBox, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    connect(buttonBox, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);

    updatePreview(widthSpin->value(), heightSpin->value());

    if (dialog.exec() == QDialog::Accepted) {
        currentImage = originalImage.scaled(
            widthSpin->value(),
            heightSpin->value(),
            Qt::IgnoreAspectRatio,
            Qt::SmoothTransformation);
        updateImagePreview();
        statusBar()->showMessage(
            tr("圖片已調整為 %1 × %2")
                .arg(currentImage.width())
                .arg(currentImage.height()),
            3000);
    }
}

void MainWindow::zoomPreviewIn()
{
    previewZoomPercent = qMin(800, previewZoomPercent + 10);
    updateImagePreview();
    statusBar()->showMessage(tr("預覽縮放：%1%").arg(previewZoomPercent), 3000);
}

void MainWindow::zoomPreviewOut()
{
    previewZoomPercent = qMax(10, previewZoomPercent - 10);
    updateImagePreview();
    statusBar()->showMessage(tr("預覽縮放：%1%").arg(previewZoomPercent), 3000);
}

void MainWindow::resetPreviewZoom()
{
    previewZoomPercent = 100;
    updateImagePreview();
    statusBar()->showMessage(tr("預覽縮放已重設：100%"), 3000);
}

void MainWindow::wheelEvent(QWheelEvent *event)
{
    if (event->modifiers() & Qt::ControlModifier) {
        if (event->angleDelta().y() > 0) {
            zoomPreviewIn();
        } else if (event->angleDelta().y() < 0) {
            zoomPreviewOut();
        }
        event->accept();
        return;
    }
    QMainWindow::wheelEvent(event);
}

void MainWindow::keyPressEvent(QKeyEvent *event)
{
    if (event->key() == Qt::Key_Plus
        || event->key() == Qt::Key_Equal) {
        zoomPreviewIn();
        event->accept();
        return;
    }
    if (event->key() == Qt::Key_Minus
        || event->key() == Qt::Key_Underscore) {
        zoomPreviewOut();
        event->accept();
        return;
    }
    if (event->key() == Qt::Key_0
        && event->modifiers() & Qt::ControlModifier) {
        resetPreviewZoom();
        event->accept();
        return;
    }
    QMainWindow::keyPressEvent(event);
}
