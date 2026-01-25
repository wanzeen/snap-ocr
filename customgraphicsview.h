#ifndef CUSTOMGRAPHICSVIEW_H
#define CUSTOMGRAPHICSVIEW_H
#include <QGraphicsView>
#include <QMouseEvent>
#include <QPainter>
#include <QPoint>
#include <QFileInfo>
// #include <QObject>

class CustomGraphicsView:public QGraphicsView
{
    Q_OBJECT
public slots:
    // 多个小区域选中，绘制矩形框
    void receiveOcrRegionSelected(const QVector<QVector<QPointF>> &boxes);

signals:
    //图片选中事件： 鼠标选中图像局部区域，通知主窗口、OCR等处理
    void signalGraphicsViewSelected(const QImage &image);
    // 图像添加事件: 图像区域拖拽、粘贴图像触发, 通知主窗口、OCR等处理
    void signalGraphicsPixmapItemAdded();
    // 图像改变事件：图像缩放，通知主窗口
    void signalGraphicsPixmapChangedDescription(QString description);

public:
    CustomGraphicsView(QWidget *parent=nullptr);   
    // 监听鼠标按下
    void mousePressEvent(QMouseEvent *event) override;
    // 鼠标移动
    void mouseMoveEvent(QMouseEvent* event) override;
    // 鼠标释放
    void mouseReleaseEvent(QMouseEvent *event) override;
    // 用于指定在拖放进入窗口时的行为
    void dragEnterEvent(QDragEnterEvent *event) override;

    // 此处必须要有调用，不然不会触发 dropEvent事件
    void dragMoveEvent(QDragMoveEvent *event) override;

    // 用于指定在拖放释放时的行为
    void dropEvent(QDropEvent *event) override ;
    // 滚轮滚动
    void wheelEvent(QWheelEvent *event) override;
    // 绘制图像
    void paintEvent(QPaintEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;
    // 图像旋转
    QImage getRotatedImage(QImage &originImage,int degree);
    // 调用场景：1. MainWindow 使用Ctr + V 粘贴图片
    //          2. MainWindow 打开图片
    //          3. 收到截图
    //          4. 当前画布收到拖拽图片
    void updatePixmap(const QImage &image);
    // void setNewPixmap(QPixmap &pixmap);
    // 接受源图像
    void receiveImage(const QImage &image);
    qreal getImageEvaluatedScaleRatio(const QImage &img);
    // 图片灰度化、评估放大提升识别效果
    QImage preprocessForOcr(const QImage &img);
    QImage getCurrImage();
    // void setImageMode(int value);
    QImage getTransformedImage();
    void refreshImageOcr();
    void setSceneSelected(bool selected){
        this->m_ocrImageFromSceneSelected = selected;
    }
    QStringList getSupportedImageExtensions() {
        return this->dt_imageExtensions;
    }

    bool saveWithBestQuality(const QImage& image, const QString& filePath) {
        QFileInfo info(filePath);
        QString ext = info.suffix().toLower();
        if (ext == "jpg" || ext == "jpeg" || ext == "jpe" || ext == "jfif") {
            // JPEG: 质量100（最高）
            return image.save(filePath, nullptr, 100);
        }
        else if (ext == "png") {
            // PNG: 无压缩（最高质量）
            return image.save(filePath, nullptr, 0);
        }
        else if (ext == "webp") {
            // WebP: 质量100（最高）
            return image.save(filePath, nullptr, 100);
        }
        else if (ext == "gif") {
            // GIF: 转换为8位色
            QImage gifImage = image;
            if (gifImage.format() != QImage::Format_Indexed8) {
                gifImage = gifImage.convertToFormat(QImage::Format_Indexed8);
            }
            return gifImage.save(filePath);
        }
        else {
            // 其他格式（BMP、TIFF等）：直接保存
            return image.save(filePath);
        }
    }

private:
    // 鼠标状态重置
    void resetMouseState();
    enum MouseState{
        Init = 0,
        Press,
        Drag,
        PressNoDrag,
        Selected,
        Refresh
    };
    // QPoint startPoint;
    // QPoint endPoint;
    QStringList dt_imageExtensions = {
                "bmp",      // Windows位图
                "cur",      // Windows光标
                "gif",      // GIF动画
                "ico",      // Windows图标
                "jfif",     // JPEG文件交换格式
                "jpeg",     // JPEG图像
                "jpg",      // JPEG图像（缩写）
                "pbm",      // 便携式位图（黑白）
                "pgm",      // 便携式灰度图
                "png",      // PNG图像
                "ppm",      // 便携式像素图
                "svg",      // 矢量图形（需要QtSvg模块）
                "svgz",     // 压缩的SVG
                "xbm",      // X11位图
                "xpm"       // X11像素图
    };
    MouseState currentMouseState = MouseState::Init;
    int oldAngleValue = 0;
    int angleValue = 0;
    qreal oldScaleValue = 1.0;
    qreal scaleValue = 1.0;
    QGraphicsScene *imageScene;
    // 原始图片
    QImage srcImage;

    QPointF scenePosStart;
    QPointF scenePosEnd;
    QRectF selectionRect;


    // 缩放比率
    // float scaleFactor = 1.5;
    // 如果是OCR绘制选区，在鼠标点击时清除选区
    bool isDrawBoxes = false;
    // 当前ocr的图片是否来自于场景
    bool m_ocrImageFromSceneSelected = false;
    // ocr识别到区域
    // QVector<QVector<QPointF>> *boxes;
    // ocr更新前备份当前图像
    // QPixmap bakPixmap;
    // 图像模式：0 默认图像可选中编辑，1 图像锁定
    // int imageMode = 0;
    // 获取当前图像
    QPixmap getCurrPixmap();

};

#endif // CUSTOMGRAPHICSVIEW_H
