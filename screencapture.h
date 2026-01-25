#ifndef SCREENCAPTURE_H
#define SCREENCAPTURE_H

#include <QDebug>
#include <QGraphicsScene>
#include <QGraphicsView>

#include <QGuiApplication>
#include <QImageWriter>
#include <QScreen>
#include <QWidget>
#include <QMouseEvent>
#include <QEvent>
#include <QVBoxLayout>
#include <QPushButton>
#include <QTimer>
#include <QMainWindow>
//#include "screenoverlay.h"
//struct ScreenItem {
//    QScreen* screen;
//    QPixmap  pixmap;   // 原始 grabWindow，保留 DPR
//};

//截屏状态
enum OperateState{
    Init = 0,
    //按下鼠标键盘开始
    Press,
    // 按下并拖动
    Drag,
    //释放鼠标完成
    Finish,
    //点击未拖动
    ClickNoDrag
};

class ScreenCapture:public QWidget
{
    Q_OBJECT
signals:
    //截图完成
    void signalCaptureFinished(const QImage &catureImage);
    void signalCaptureCancel();

public:
    ScreenCapture(QWidget *parent=nullptr);
    void initScreenPixmap();
    void setCapturePreference(bool isAutoOcr);

protected:
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent* event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;
    void mouseDoubleClickEvent(QMouseEvent *event) override;
    // 快捷键
    void keyPressEvent(QKeyEvent *event) override;
    void paintEvent(QPaintEvent *event) override;

    // 逻辑坐标转物理坐标（核心）
    QPoint logicalToPhysicalPoint(const QPoint &logicalPoint);
    QRect logicalToPhysicalRect(const QRect &logicalRect);
     QPixmap captureScreenArea(const QRect &logicalRect);
    void drawSelectionInfo(QPainter &painter, const QRect &selectionRect);


private:
    QPixmap m_fullScreenPixmap;
    // QPainter painter;
    OperateState currentOperate;
    QPoint startPoint;
    QPoint endPoint;
    QRect lastRect;
    qreal scaleFactor = 1.0;
    bool isDoubleClick = false;
    bool isAutoOcr = false;
    //QList<ScreenItem> items;
    //QList<ScreenOverlay*> overlays;
    void sendScreenImage(const QPixmap &pixmap);
};

#endif // SCREENCAPTURE_H
