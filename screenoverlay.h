
#include <QScreen>
#include <QWidget>
#include <QPixmap>
#include <QPainter>
#include <QMouseEvent>
#include <qwindow.h>
#include <QWindow> 

class ScreenOverlay : public QWidget
{
    //Q_OBJECT
public:
    ScreenOverlay(QScreen* screen, const QPixmap& pix)
        : m_screen(screen), m_pixmap(pix)
    {
      /*  setWindowFlags(Qt::Window |
            Qt::FramelessWindowHint |
            Qt::Tool |
            Qt::WindowStaysOnTopHint);*/
        setWindowFlags(Qt::FramelessWindowHint |
            Qt::WindowStaysOnTopHint);

        setAttribute(Qt::WA_TranslucentBackground);
        setAttribute(Qt::WA_ShowWithoutActivating);
        setMouseTracking(true);
        // ⭐ 关键：窗口只覆盖这个屏幕
        QRect geo = screen->geometry();
        setGeometry(geo);
        this->createWinId();        // 强制创建原生窗口
        // ⭐ 关键：告诉 Qt 这个窗口属于哪个屏幕
        QWindow* mainWindow = windowHandle();
        if (!mainWindow) {
            qDebug() << "输出mainWindow is null";
        }
        this->windowHandle()->setScreen(screen);
        // setScreen(screen);
        show();
    }

protected:
    void paintEvent(QPaintEvent*) override
    {
        QPainter painter(this);

        // 直接画 pixmap，Qt 会自动处理 DPR
        painter.drawPixmap(0, 0, m_pixmap);

        // 你可以在这里画选框
        // painter.setPen(QPen(Qt::red, 2));
        // painter.drawRect(selectionRect);
    }
    void mousePressEvent(QMouseEvent* e)
    {
        QPoint globalPos = mapToGlobal(e->pos());
        qDebug() << "globalPos=" << globalPos;
        // 把 globalPos 交给统一管理器
    }

private:
    QScreen* m_screen;
    QPixmap  m_pixmap;
};
