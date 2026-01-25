#include "imagetool.h"

ImageWindow::ImageWindow(QWidget *parent): QMainWindow(parent){
    // 创建 QLabel 对象
    label = new QLabel();
    // 创建 QScrollArea 对象
    scrollArea = new QScrollArea();
    scrollArea->setWidget(label);
    this->setCentralWidget(scrollArea);
}
void ImageWindow::displayImage(QImage image,QString title){
    // 将图像设置为 QLabel 的图像
    this->setWindowTitle(title);
    label->setPixmap(QPixmap::fromImage(image));
    // 调整QScrollArea的大小以适应图像
    // qDebug()<<"image width:"<<image.width()<<", height:"<<image.height();
    label->resize(image.width(), image.height());
    this->show();
}

ImageWindow::~ImageWindow(){
    delete label;
    delete scrollArea;
    // qDebug()<<"delete ImageTool.";
}



static Pix *toPix(QImage &qImage){
    Pix *pix = pixCreate(qImage.width(), qImage.height(), 32);
    for (int y = 0; y < qImage.height(); ++y) {
        for (int x = 0; x < qImage.width(); ++x) {
            QColor color = qImage.pixel(x, y);
            pixSetPixel(pix, x, y, color.rgb());
        }
    }
    return pix;
}


// static l_uint32 pixMakeRGB(l_uint32 rval, l_uint32 gval, l_uint32 bval) {
//     return (rval << 24) | (gval << 16) | (bval << 8);
// }




// PIX* ImageTool::qImageToPix(const QImage &qImage){
//     PIX *pix = pixCreate(qImage.width(), qImage.height(), 32);
//     for (int y = 0; y < qImage.height(); ++y) {
//         for (int x = 0; x < qImage.width(); ++x) {
//             QColor color = qImage.pixel(x, y);
//             pixSetPixel(pix, x, y, color.rgb());
//         }
//     }
//     return pix;
// }

// PIX* ImageTool::qImageToPix(const QImage &qImage){
//     if(qImage.isNull()) return nullptr;
// 
//     QImage tmp = qImage;
// 
//     // 保证 OCR 世界使用 DPR=1
//     if(tmp.devicePixelRatio() != 1.0)
//         tmp.setDevicePixelRatio(1.0);
// 
//     // 确保格式为 ARGB32 / RGB32
//     if(tmp.format() != QImage::Format_ARGB32 && tmp.format() != QImage::Format_RGB32)
//         tmp = tmp.convertToFormat(QImage::Format_ARGB32);
// 
//     // 创建 PIX* 对象
//     PIX *pix = pixCreate(tmp.width(), tmp.height(), 32);
// 
//     // 直接 memcpy 整张图片
//     memcpy(pixGetData(pix), tmp.bits(), tmp.height() * tmp.bytesPerLine());
// 
//     return pix;
// }

// PIX* ImageTool::qImageToPix(const QImage& qImage)
// {
//     if (qImage.isNull())
//         return nullptr;
// 
//     QImage img = qImage;
// 
//     if (img.devicePixelRatio() != 1.0)
//         img.setDevicePixelRatio(1.0);
// 
//     img = img.convertToFormat(QImage::Format_ARGB32);
// 
//     const int w = img.width();
//     const int h = img.height();
// 
//     PIX* pix = pixCreate(w, h, 32);
//     if (!pix)
//         return nullptr;
//     l_uint32* pixData = pixGetData(pix);
//     const int pixWpl = pixGetWpl(pix);
//     const uchar* src = img.constBits();
//     const int srcStride = img.bytesPerLine();
//     qDebug() << "srcStride=" << srcStride << ",pixWpl=" << pixWpl;
//     for (int y = 0; y < h; ++y) {
//         memcpy(
//             pixData + y * pixWpl,
//             src + y * srcStride,
//             static_cast<size_t>(w) * 4   // ⚠️ 只拷贝有效像素
//         );
//     }
//     return pix;
// }
PIX* ImageTool::qImageToPix(const QImage& qImage)
{
    if (qImage.isNull())
        return nullptr;
    // 转为 32 位格式
    QImage img = qImage.convertToFormat(QImage::Format_ARGB32);
    // 移除 HiDPI 缩放影响
    if (!qFuzzyCompare(img.devicePixelRatio(), 1.0)) {
        img = img.copy();       // 创建独立副本
        img.setDevicePixelRatio(1.0);
    }
    const int w = img.width();
    const int h = img.height();
    PIX* pix = pixCreate(w, h, 32);
    if (!pix) {
        qWarning() << "Failed to create PIX";
        return nullptr;
    }
    l_uint32* pixData = pixGetData(pix);
    const int pixWpl = pixGetWpl(pix);
    const uchar* src = img.constBits();
    const int imgBytesPerLine = img.bytesPerLine();
    // 判断是否可以直接 memcpy
    if (imgBytesPerLine == pixWpl * 4) {
        // 直接逐行 memcpy，最快
        for (int y = 0; y < h; ++y) {
            memcpy(pixData + y * pixWpl, src + y * imgBytesPerLine, static_cast<size_t>(w) * 4);
        }
    }
    else {
        // 行字节不匹配，逐像素拷贝（最安全）
        for (int y = 0; y < h; ++y) {
            const l_uint32* srcLine = reinterpret_cast<const l_uint32*>(src + y * imgBytesPerLine);
            l_uint32* dstLine = pixData + y * pixWpl;
            for (int x = 0; x < w; ++x) {
                dstLine[x] = srcLine[x];
            }
        }
    }

    return pix;
}




void ImageTool::showImage(QImage image,QString title, QWidget* parent)
{
    ImageWindow *window = new ImageWindow(parent);
    
    // 如果没有父对象，设置自动删除，避免内存泄漏
    if (!parent) {
        window->setAttribute(Qt::WA_DeleteOnClose);
    }
    window->displayImage(image,title);
}


