#include "mainwindow.h"

#include "ui_ui_mainwindow.h"

#include <QAction>
#include <QFileDialog>
#include <QImageReader>
#include <QIcon>
#include <QKeySequence>
#include <QLabel>
#include <QMenu>
#include <QResizeEvent>
#include <QScrollArea>
#include <QStyle>
#include <QStatusBar>
#include <QToolBar>
#include <QVBoxLayout>
#include <QPixmap>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), ui(new Ui::MainWindow), imageLabel(new QLabel)
{
    ui->setupUi(this);
    setWindowTitle(tr("影像處理工具"));
    setWindowIcon(QIcon(QStringLiteral(":/images/editor.png")));

    imageLabel->setObjectName(QStringLiteral("imagePreview"));
    imageLabel->setAlignment(Qt::AlignCenter);
    imageLabel->setMinimumSize(0, 0);
    imageLabel->setText(tr("請從 File > Open Image... 載入影像"));
    auto *scrollArea = new QScrollArea(ui->centralwidget);
    scrollArea->setObjectName(QStringLiteral("imageWorkspace"));
    scrollArea->setAlignment(Qt::AlignCenter);
    scrollArea->setWidgetResizable(true);
    scrollArea->setWidget(imageLabel);
    auto *layout = new QVBoxLayout(ui->centralwidget);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->addWidget(scrollArea);

    auto *openAction = new QAction(QIcon(QStringLiteral(":/images/open.png")),
                                   tr("Open Image..."), this);
    openAction->setShortcut(QKeySequence::Open);
    openAction->setStatusTip(tr("開啟影像"));

    closeAction = new QAction(style()->standardIcon(QStyle::SP_DialogCloseButton),
                              tr("Close Image"), this);
    closeAction->setShortcut(QKeySequence(QStringLiteral("Ctrl+W")));
    closeAction->setStatusTip(tr("關閉目前影像"));
    closeAction->setEnabled(false);

    auto *saveAction = new QAction(QIcon(QStringLiteral(":/images/save.png")),
                                   tr("Save"), this);
    saveAction->setShortcut(QKeySequence::Save);
    saveAction->setStatusTip(tr("儲存影像"));

    auto *saveAsAction = new QAction(QIcon(QStringLiteral(":/images/asave.png")),
                                     tr("Save As..."), this);
    saveAsAction->setShortcut(QKeySequence::SaveAs);
    saveAsAction->setStatusTip(tr("另存影像"));

    auto *exitAction = new QAction(style()->standardIcon(QStyle::SP_DialogCloseButton),
                                   tr("Exit"), this);
    exitAction->setShortcut(QKeySequence::Quit);

    auto *fileMenu = ui->menubar->addMenu(tr("&File"));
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

    auto *editMenu = ui->menubar->addMenu(tr("&Edit"));
    auto *undoAction = new QAction(QIcon(QStringLiteral(":/images/undo.png")),
                                   tr("Undo"), this);
    undoAction->setShortcut(QKeySequence::Undo);
    auto *redoAction = new QAction(style()->standardIcon(QStyle::SP_ArrowForward),
                                   tr("Redo"), this);
    redoAction->setShortcut(QKeySequence::Redo);
    auto *cutAction = new QAction(QIcon(QStringLiteral(":/images/cut.png")),
                                  tr("Cut"), this);
    cutAction->setShortcut(QKeySequence::Cut);
    auto *copyAction = new QAction(QIcon(QStringLiteral(":/images/copy.png")),
                                   tr("Copy"), this);
    copyAction->setShortcut(QKeySequence::Copy);
    auto *pasteAction = new QAction(QIcon(QStringLiteral(":/images/paste.png")),
                                    tr("Paste"), this);
    pasteAction->setShortcut(QKeySequence::Paste);
    auto *findAction = new QAction(QIcon(QStringLiteral(":/images/find.png")),
                                   tr("Find..."), this);
    findAction->setShortcut(QKeySequence::Find);
    editMenu->addAction(undoAction);
    editMenu->addAction(redoAction);
    editMenu->addSeparator();
    editMenu->addAction(cutAction);
    editMenu->addAction(copyAction);
    editMenu->addAction(pasteAction);
    editMenu->addSeparator();
    editMenu->addAction(findAction);

    auto *toolBar = addToolBar(tr("Main Toolbar"));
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

    auto *imageMenu = ui->menubar->addMenu(tr("&Image"));
    auto *resizeAction = imageMenu->addAction(style()->standardIcon(QStyle::SP_FileDialogDetailedView),
                                               tr("Resize..."));
    resizeAction->setShortcut(QKeySequence(QStringLiteral("Ctrl+Shift+R")));
    auto *rotateAction = imageMenu->addAction(style()->standardIcon(QStyle::SP_BrowserReload),
                                               tr("Rotate..."));
    rotateAction->setShortcut(QKeySequence(QStringLiteral("Ctrl+R")));
    auto *flipAction = imageMenu->addAction(style()->standardIcon(QStyle::SP_ArrowUp),
                                             tr("Flip"));
    flipAction->setShortcut(QKeySequence(QStringLiteral("Ctrl+Shift+F")));
    auto *grayscaleAction = imageMenu->addAction(style()->standardIcon(QStyle::SP_ComputerIcon),
                                                  tr("Grayscale"));
    grayscaleAction->setShortcut(QKeySequence(QStringLiteral("Ctrl+G")));

    const QList<QAction *> placeholderActions = {
        undoAction, redoAction, cutAction, copyAction, pasteAction, findAction,
        resizeAction, rotateAction, flipAction, grayscaleAction
    };
    for (QAction *action : placeholderActions) {
        connect(action, &QAction::triggered, this, [this, action] {
            statusBar()->showMessage(tr("%1：尚未實作").arg(action->text()), 3000);
        });
    }
    for (QAction *action : imageMenu->actions()) {
        connect(action, &QAction::triggered, this, [this, action] {
            statusBar()->showMessage(tr("%1：尚未實作").arg(action->text()), 3000);
        });
    }
    statusBar()->showMessage(tr("就緒"));
}

void MainWindow::openImage()
{
    const QString filePath = QFileDialog::getOpenFileName(
        this, tr("Open Image"), QString(),
        tr("Images (*.png *.jpg *.jpeg *.bmp)"));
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
    imageLabel->clear();
    imageLabel->setText(tr("請從 File > Open Image... 載入影像"));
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

    const QImage scaledImage = currentImage.scaled(
        scrollArea->viewport()->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation);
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
        this, tr("Save Image As"), currentImagePath,
        tr("PNG Image (*.png);;JPEG Image (*.jpg *.jpeg);;BMP Image (*.bmp)"));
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
