#include "screencapture.h"
#include <windows.h>
#include "imagetool.h"
//#include <QtWin> // QtWin::fromHBITMAP

ScreenCapture::ScreenCapture(QWidget* parent) :QWidget(parent) {
    this->setWindowFlags(Qt::FramelessWindowHint | Qt::WindowStaysOnTopHint);
    this->setWindowState(Qt::WindowActive | Qt::WindowFullScreen);
    this->setMouseTracking(true);

    ////
    QList<QScreen*> screens = QGuiApplication::screens();

    // 计算总桌面物理尺寸
    int totalWidth = 0;
    int maxHeight = 0;

    for (auto screen : screens) {
        QPixmap pix = screen->grabWindow(0); // 物理像素
        totalWidth += pix.width();           // 累加物理宽度
        maxHeight = qMax(maxHeight, pix.height());
    }

    // 创建 QWidget 覆盖所有屏幕
    // this->setWindowFlags(Qt::Window | Qt::FramelessWindowHint);
    this->resize(totalWidth, maxHeight);
    this->move(0, 0); // 顶层窗口从左上角开始
    this->show();

    ////

    // currentOperate = OperateState::Init;
    initScreenPixmap();
}


 void ScreenCapture::initScreenPixmap()
 {
     //qDebug() << "initScreenPixmap";
     QPoint cursorPos = QCursor::pos();
     QScreen* currentScreen = QGuiApplication::screenAt(cursorPos);
     if (!currentScreen) {
         currentScreen = QGuiApplication::primaryScreen();
            qDebug() << "获取不到 currentScreen，采用默认屏幕" ;
     }  
     if(!currentScreen){
         qDebug() << "无法获取 currentScreen";
         return;
     }
    /* if (currentScreen) {
         qDebug() << "========== 当前屏幕信息 ==========";
         qDebug() << "鼠标位置:" << cursorPos;
         qDebug() << "屏幕名称:" << currentScreen->name();
         qDebug() << "缩放因子:" << currentScreen->devicePixelRatio();
         qDebug() << "逻辑DPI:" << currentScreen->logicalDotsPerInch();
         qDebug() << "物理DPI:" << currentScreen->physicalDotsPerInch();
         qDebug() << "屏幕尺寸:" << currentScreen->size();
         qDebug() << "可用区域:" << currentScreen->availableGeometry();
         qDebug() << "屏幕位置:" << currentScreen->geometry();
         qDebug() << "虚拟几何:" << currentScreen->virtualGeometry();
         qDebug() << "=================================";
      }   */
     QRect screenRect = currentScreen->geometry();
     // ⚠️ 设置窗口位置用 geometry
     this->setGeometry(screenRect);
     scaleFactor = currentScreen->devicePixelRatio();
     // ✅ 抓当前屏幕：不要传 geometry 的 x/y
     m_fullScreenPixmap = currentScreen->grabWindow(
         0,
         0,
         0,
         screenRect.width(),
         screenRect.height()
     );
     currentOperate = OperateState::Init;
     int width = m_fullScreenPixmap.width();
     int height = m_fullScreenPixmap.height();
     QPoint center(width / 2, height / 2);
     startPoint = center;
     endPoint = center;
 }



// 逻辑坐标转物理坐标（点）
QPoint ScreenCapture::logicalToPhysicalPoint(const QPoint& logicalPoint) {
    return QPoint(
        logicalPoint.x() * scaleFactor,
        logicalPoint.y() * scaleFactor
    );
}

// 逻辑坐标转物理坐标（矩形）
QRect ScreenCapture::logicalToPhysicalRect(const QRect& logicalRect) {
    return QRect(
        logicalRect.x() * scaleFactor,
        logicalRect.y() * scaleFactor,
        logicalRect.width() * scaleFactor,
        logicalRect.height() * scaleFactor
    );
}

void ScreenCapture::setCapturePreference(bool isAutoOcr) {
    this->isAutoOcr = isAutoOcr;
}


// 截取指定区域
QPixmap ScreenCapture::captureScreenArea(const QRect& logicalRect) {
    if (!m_fullScreenPixmap || logicalRect.isEmpty()) {
        return QPixmap();
    }
    // 转换为物理坐标
    QRect physicalRect = logicalToPhysicalRect(logicalRect);
    // 截取屏幕区域
    QPixmap screenshot = m_fullScreenPixmap.copy(physicalRect);
    return screenshot;
}

void ScreenCapture::mousePressEvent(QMouseEvent* event) {
    // qDebug() << "press:" << event->type() << ",btn:" << event->button();
    if (event->button() != Qt::LeftButton) {
        return;
    }
    //上次也是点击
    currentOperate = OperateState::Press;
    // 开始记录鼠标移动事件
    // QMouseEvent *mouseEvent = static_cast<QMouseEvent*>(event);
    // 获取鼠标按下的位置
    startPoint = event->pos();
    endPoint = event->pos();
    update();
    //qDebug()<<"press";
    //eventHandler(event);
    //return QWidget::mousePressEvent(event);
}
void ScreenCapture::mouseMoveEvent(QMouseEvent* event) {
    // qDebug() << "move:" << event->type() << ",pos=" << event->pos();
    if (lastRect.contains(event->pos())) {
        this->setCursor(Qt::PointingHandCursor);
    }
    else {
        this->setCursor(Qt::ArrowCursor);
    }

    // 更新选定的区域
    if (currentOperate == OperateState::Press || currentOperate == OperateState::Drag)
    {
        // QMouseEvent *mouseEvent = static_cast<QMouseEvent*>(event);
        this->setCursor(Qt::ArrowCursor);
        currentOperate = OperateState::Drag;
        endPoint = event->pos();
        // qDebug()<<"end pos:"<<endPoint;
        update();
    }
}

void ScreenCapture::sendScreenImage(const QPixmap& pixmap) {
    // qDebug() << "pixmap.size=" << pixmap.size() << ",dpr=" << pixmap.devicePixelRatio();
    QImage img = pixmap.toImage();
    emit signalCaptureFinished(img);
}

void ScreenCapture::mouseReleaseEvent(QMouseEvent* event) {
    // qDebug() << "release:" << event->type() << ", btn:" << event->button();;
    //不是鼠标左键
    if (event->button() != Qt::LeftButton) {
        return;
    }
    //只是点击事件
    if (currentOperate != OperateState::Drag) {
        currentOperate = OperateState::ClickNoDrag;
        this->update();
        return;
    }
    currentOperate = OperateState::Finish;
    endPoint = event->pos();
    // qDebug()<<"release end pos:"<<endPoint;

    if (isAutoOcr) {
        // 计算选择区域（逻辑坐标）
        QRect selectionRect = QRect(startPoint, endPoint).normalized();
        QPixmap capturedPixmap = captureScreenArea(selectionRect);
        // QRect rect(startPoint, endPoint);
        // QPixmap capturedPixmap = m_fullScreenPixmap.copy(rect);
        // emit signalCaptureFinished(capturedPixmap.toImage());
        sendScreenImage(capturedPixmap);
        this->close();
    }
    else {
        this->update();
    }
}


void ScreenCapture::keyPressEvent(QKeyEvent* event)
{
    //Eeter键完成截图
    if (event->key() == Qt::Key_Return || event->key() == Qt::Key_Enter)
    {
        QPixmap capturedPixmap = captureScreenArea(lastRect);
        // qDebug() << "发送截屏大小：" << capturedPixmap.size();
        sendScreenImage(capturedPixmap);
        // emit signalCaptureFinished(capturedPixmap.toImage());
        this->close();
    }
    //Esc键退出截图
    if (event->key() == Qt::Key_Escape)
    {
        emit signalCaptureCancel();
        this->close();
        // qDebug() << "已取消截屏.";
    }
}

void ScreenCapture::mouseDoubleClickEvent(QMouseEvent* event) {
    //qDebug()<<"doubleClick.";
    if (this->cursor().shape() == Qt::PointingHandCursor) {
        isDoubleClick = true;
        QPixmap capturedPixmap = captureScreenArea(lastRect);
        sendScreenImage(capturedPixmap);
        // emit signalCaptureFinished(capturedPixmap.toImage());
        this->close();
        // qDebug() << "双击鼠标发送的截屏大小：" << capturedPixmap.size();
    }
    else {
        isDoubleClick = false;
    }

}

void ScreenCapture::paintEvent(QPaintEvent* event)
{
    QWidget::paintEvent(event);
    QPainter painter(this);
    //开始绘制，以当前窗口作为绘制设备
    // painter.begin(this);
    //设置阴影
    QColor shadowColor = QColor(0, 0, 0, 120);
    QColor selectionColor = QColor(0, 180, 255);
    //  绘制全屏背景
    painter.drawPixmap(0, 0, m_fullScreenPixmap);

    //  绘制半透明覆盖层（阴影）
    painter.fillRect(this->rect(), shadowColor);

    // 计算选择区域（逻辑坐标）
    QRect selectionRect = QRect(startPoint, endPoint).normalized();

    // 调试输出
    if (isDoubleClick) {
        painter.setPen(QPen(selectionColor, 2));
        painter.drawText(lastRect, Qt::AlignCenter, "正在识别选区文字...");
        // painter.end();
        isDoubleClick = false;
        return;
    }

    //获取选中的图片区域，不是一个点的时候开始截图
    if (selectionRect.width() > 1 && selectionRect.height() > 1) {
        // 清除选中区域的阴影
        painter.setCompositionMode(QPainter::CompositionMode_Clear);
        painter.fillRect(selectionRect, Qt::transparent);
        painter.setCompositionMode(QPainter::CompositionMode_SourceOver);
        // 截取并绘制选中区域的图片，关键：使用物理坐标截取，逻辑坐标绘制
        QPixmap capturedPixmap = captureScreenArea(selectionRect);

        // 绘制到逻辑坐标位置
        painter.drawPixmap(selectionRect.topLeft(), capturedPixmap);
        // 绘制选中的边框（逻辑坐标）
        painter.setPen(QPen(selectionColor, 2));
        painter.drawRect(selectionRect);

        //  绘制边框内阴影（增强视觉效果）
        painter.setPen(QPen(QColor(0, 0, 0, 80), 1));
        painter.drawRect(selectionRect.adjusted(1, 1, -1, -1));
        //  绘制尺寸信息
        drawSelectionInfo(painter, selectionRect);
    }
    painter.setPen(QPen(selectionColor, 2));
    if (currentOperate == OperateState::Init) {
        painter.drawText(event->rect(), Qt::AlignCenter, "按住【鼠标左键】并拖动开始截图");
    }
    else if (currentOperate == OperateState::Finish) {
        painter.drawText(selectionRect, Qt::AlignCenter, "按下【Enter键】或【鼠标左键双击】识别选区文字");
        lastRect = selectionRect;
    }
    else if (currentOperate == OperateState::ClickNoDrag) {
        painter.drawText(event->rect(), Qt::AlignCenter, "未选中截图，请按住【鼠标左键】并拖动开始截图");
    }
    // painter.end();

}

void ScreenCapture::drawSelectionInfo(QPainter& painter, const QRect& selectionRect)
{

    if (selectionRect.isEmpty())
        return;
    // QPainter painter(this);
    // 计算显示的尺寸（逻辑坐标）
    const int w = selectionRect.width();
    const int h = selectionRect.height();

    const QString text = QString("%1 × %2").arg(w).arg(h);

    // 字体（轻微加粗，易读）
    QFont font = painter.font();
    font.setPointSize(10);
    font.setBold(true);
    painter.setFont(font);

    // 计算文本尺寸
    QFontMetrics fm(font);
    const QSize textSize = fm.size(Qt::TextSingleLine, text);

    const int padding = 6;
    QRect infoRect(0, 0,
        textSize.width() + padding * 2,
        textSize.height() + padding * 2);

    // 默认放在选区左上角外侧
    QPoint pos = selectionRect.topLeft()
        + QPoint(0, -infoRect.height() - 4);

    // 如果顶部放不下，放到选区内部左上角
    if (pos.y() < 0) {
        pos = selectionRect.topLeft() + QPoint(4, 4);
    }

    infoRect.moveTopLeft(pos);

    // 画半透明背景
    painter.setPen(Qt::NoPen);
    painter.setBrush(QColor(0, 0, 0, 160));
    painter.drawRoundedRect(infoRect, 4, 4);

    // 画文字
    painter.setPen(Qt::white);
    painter.drawText(infoRect, Qt::AlignCenter, text);
}


