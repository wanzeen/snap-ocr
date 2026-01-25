#include "customgraphicsview.h"
#include <QGraphicsPixmapItem>
#include <QFileInfo>
#include <QMouseEvent>
#include <QMimeData>
#include <QGraphicsScene>
#include "imagetool.h"
CustomGraphicsView::CustomGraphicsView(QWidget *parent):QGraphicsView(parent) {
    // qDebug()<<"初始化CustomGraphicsView.";
    // setViewportUpdateMode(QGraphicsView::MinimalViewportUpdate);
    setAcceptDrops(true); 
    imageScene = new QGraphicsScene(this);
    //imageScene->setSceneRect()
    setScene(imageScene);
    // 恢复更新
    setViewportUpdateMode(QGraphicsView::FullViewportUpdate);
}



void CustomGraphicsView::resetMouseState(){
    this->currentMouseState = MouseState::Init;
    scenePosStart = QPointF(0,0);
    scenePosEnd = QPointF(0,0);
    selectionRect = QRectF();

}
void CustomGraphicsView::mousePressEvent(QMouseEvent *event) {
    // qDebug()<<"mousePressEvent isDrawBoxes="<<isDrawBoxes<<", bakPixmap.isnull="<<bakPixmap.isNull();
    // if(this->imageMode==1){
    //     return;
    // }
    if(isDrawBoxes){
        // 清除选区
        QImage image = getTransformedImage();
        if(!image.isNull()){
            // QPixmap copyPixmap = QPixmap::fromImage(image);
            this->updatePixmap(image);
        }
        isDrawBoxes = false;

    }
    if(event->button() != Qt::LeftButton){
        return;
    }
    // startPoint = event->pos();
    // 转换鼠标按下的位置到场景坐标系
    // qDebug()<<"press startPoint:"<<startPoint;

    scenePosStart = this->mapToScene(event->pos());
    scenePosEnd = scenePosStart;
    //qDebug()<<"press scenePos:"<<scenePos;

    //endPoint = event->pos();
    currentMouseState = MouseState::Press;
    this->viewport()->update();
}
void CustomGraphicsView::mouseMoveEvent(QMouseEvent* event){
    // qDebug()<<"mouseMoveEvent...";
    // if(this->imageMode==1){
    //     return;
    // }
    if (window()->isActiveWindow()) {
        QGraphicsView::mouseMoveEvent(event);
    } else {
        window()->activateWindow();
    }
    // 更新选定的区域
    if (currentMouseState == MouseState::Press || currentMouseState == MouseState::Drag)
    {
        currentMouseState = MouseState::Drag;
        // endPoint = event->pos();
        scenePosEnd = this->mapToScene(event->pos());
        this->viewport()->update();
    }
}
void CustomGraphicsView::mouseReleaseEvent(QMouseEvent *event) {
     // qDebug()<<"mouseRelease...";
    // if(this->imageMode==1){
    //     return;
    // }
    if(event->button() != Qt::LeftButton){
        return;
    }
    //只是点击事件
    if(currentMouseState != MouseState::Drag){
        currentMouseState = MouseState::PressNoDrag;
        // this->viewport()->update();
        // qDebug() << "release is not drag";
        return;
    }
    //选中
    // currentMouseState = MouseState::Selected;

    // endPoint = event->pos();

    scenePosEnd = this->mapToScene(event->pos());
    // qDebug()<<"release endPoint:"<<endPoint;
    // qDebug()<<"release scenePosEnd:"<<scenePosEnd;

    if(!this->scene()->items().isEmpty()){
        //刷新选区，消除选中样式
        currentMouseState = MouseState::Refresh;
        this->viewport()->update();
        // 合并两个坐标为一个矩形选框
        // QRect selectedRect(startPoint, endPoint);
        // 计算矩形区域
        selectionRect = QRectF(scenePosStart, scenePosEnd).normalized();
        // qDebug() << "selectionRect=" << selectionRect.size();
        if (selectionRect.width() < 8 || selectionRect.height() < 8) {
            // qDebug() << "选区太小，跳过 OCR";
            return; // 直接返回，不调用 OCR
        }

        //截图选区图片
        // QPixmap selectedPixmap = this->grab(selectedRect);
        QPixmap pixmap = getCurrPixmap();
        qreal scaleFactor = pixmap.devicePixelRatio();
        // 也可以是QImage
        QSize selectedSize(qRound(selectionRect.width() * scaleFactor),
            qRound(selectionRect.height() * scaleFactor));

        // 也可以是QImage
        QImage selectedImage(selectedSize, QImage::Format_ARGB32);
        // 选中区域图像大小
        // QPixmap  selectedImage(selectionRect.size().toSize());
        // QImage fullImage(this->sceneRect().size().toSize(), QImage::Format_ARGB32);
        selectedImage.fill(Qt::transparent);
        QPainter painter(&selectedImage);
        // 设置抗锯齿渲染，减少图像边缘锯齿效果的技术，使得图像边缘更加平滑和清晰
        painter.setRenderHint(QPainter::Antialiasing);
        // 将selectedRect矩形在场景坐标系中进行平移，使其位置与场景的左上角对齐，然后将结果保存在sceneRect中
        // qDebug()<<"selectionRect="<<selectionRect;
        QRectF sceneRect = selectionRect.translated(imageScene->sceneRect().topLeft());
        // qDebug()<<"sceneRect="<<sceneRect;
        // 将场景中的选中区域渲染到图像中时，只渲染sceneRect所指定的部分
        // imageScene->render(&painter, QRectF(), sceneRect);
        imageScene->render(&painter, QRectF(selectedImage.rect()), sceneRect);
        // ImageTool::showImage(selectedImage, "手动选择");
        // painter.end();
        // 显示图像
        // ImageTool::showImage(selectedImage.toImage(),"选中预览");
        // testTransform(selectedPixmap);
        // qDebug()<<"选中区域 size="<<selectedImage.size()<<"ratio="<<selectedImage.devicePixelRatio();
        emit signalGraphicsViewSelected(selectedImage);
         this->m_ocrImageFromSceneSelected = true;
        // 重新刷新选区为选中状态
        currentMouseState = MouseState::Selected;
        this->viewport()->update();
    }
}
void CustomGraphicsView::refreshImageOcr(){
    QRectF selectionRect = imageScene->sceneRect();
    QPixmap pixmap = getCurrPixmap();
    // qDebug() << "刷新识别图片大小：" << pixmap.size() << ",缩放比率：" << pixmap.devicePixelRatio();

    // qDebug() << "pixmap.size()=" << pixmap.size() << ",ratio=" << pixmap.devicePixelRatio();
    // qDebug() << "image.size()=" << pixmap.toImage().size() << ",ratio=" << pixmap.toImage().devicePixelRatio();
    qreal scaleFactor = pixmap.devicePixelRatio();
    // 也可以是QImage
    QSize selectedSize(qRound(selectionRect.width() * scaleFactor),
        qRound(selectionRect.height() * scaleFactor));

    QImage selectedImage(selectedSize, QImage::Format_ARGB32);
    // 选中区域图像大小
    // QPixmap  selectedImage(selectionRect.size().toSize());
    // QImage fullImage(this->sceneRect().size().toSize(), QImage::Format_ARGB32);
    selectedImage.fill(Qt::transparent);
    QPainter painter(&selectedImage);
    // 设置抗锯齿渲染，减少图像边缘锯齿效果的技术，使得图像边缘更加平滑和清晰
    painter.setRenderHint(QPainter::Antialiasing);
    // 将selectedRect矩形在场景坐标系中进行平移，使其位置与场景的左上角对齐，然后将结果保存在sceneRect中
    // qDebug()<<"selectionRect="<<selectionRect;
    QRectF sceneRect = selectionRect.translated(imageScene->sceneRect().topLeft());
    // qDebug()<<"sceneRect="<<sceneRect;
    // 将场景中的选中区域渲染到图像中时，只渲染sceneRect所指定的部分
    // imageScene->render(&painter, QRectF(), sceneRect);
    imageScene->render(&painter, QRectF(selectedImage.rect()), sceneRect);

    // qDebug() << "selectedImage.size()=" << selectionRect.size() << ",ratio=" << selectedImage.devicePixelRatio();

    // ImageTool::showImage(selectedImage,"识别图片",this);
    // 一个 box 的四个点
    QVector<QVector<QPointF>> selectedPints;
    

    QVector<QPointF> box;
    // 假设 selectionRect 是选区，scaleFactor 是缩放比例
    QRectF scaledRect = QRectF(
        selectionRect.topLeft() * scaleFactor,
        selectionRect.bottomRight() * scaleFactor
    );
    // 使用半像素对齐左上角，右下角不减，保证右下边可见
    box.append(scaledRect.topLeft() + QPointF(1, 1));          // 左上，落在像素中心
    box.append(scaledRect.topRight() + QPointF(-1, 1));         // 右上
    box.append(scaledRect.bottomRight() + QPointF(-1, -1));     // 右下
    box.append(scaledRect.bottomLeft() + QPointF(1, -1));       // 左下
    selectedPints.append(box);
    receiveOcrRegionSelected(selectedPints);

    // painter.end();
    // 显示图像
    // ImageTool::showImage(selectedImage.toImage(),"选中预览");
    // testTransform(selectedPixmap);
    // qDebug()<<"refreshImageOcr 选中区域 size="<<selectedImage.size()<<"ratio="<<selectedImage.devicePixelRatio();
    emit signalGraphicsViewSelected(selectedImage);
    this->m_ocrImageFromSceneSelected = true;
    // 重新刷新选区为选中状态
    // currentMouseState = MouseState::Selected;
    // this->viewport()->update();
}

// 常见颜色：
// QColor(0,0,255) 标准蓝色
// QColor(255, 0, 0) 红色

void CustomGraphicsView::paintEvent(QPaintEvent *event){
    // qDebug()<<"View Paint Event.";
    QGraphicsView::paintEvent(event);
    //开始绘制，以当前窗口作为绘制设备
    QPainter painter(this->viewport());
    // 绘制选区
    if(this->scene()->items().isEmpty()){
     
        // qDebug()<<"items is empty";
        //painter.setPen(QPen(QColor(0, 180, 255,128), 2));
        // 创建一个QPen对象并设置颜色为浅黑色
        QPen pen(Qt::darkGray);
        painter.setPen(pen);
        painter.drawText(event->rect(), Qt::AlignCenter, "拖放或【Ctr+V】粘贴图片");
    }

    // qDebug()<<"painting w="<<this->width()<<", h:"<<this->height();
    // qDebug()<<"currentMouseState:"<<currentMouseState;
    if(currentMouseState==MouseState::Init || currentMouseState == MouseState::Refresh || this->scene()->items().isEmpty()){
        // qDebug()<<"paintEvent return.";
        // painter.end();
        return;
    }

    QPointF topLeft = this->mapFromScene(scenePosStart);
    QPointF bottomRight = this->mapFromScene(scenePosEnd);
    QRectF sceneRect(topLeft, bottomRight);
    // 获取矩形边界和视口部分的交集，以确保获取整个图像区域
    QRectF selectedRect = sceneRect.intersected(this->viewport()->rect());
    //QRect selectedRect(startPoint, endPoint);
    //qDebug()<<"selected area  w:"<<selectedRect.width()<<", h:"<<selectedRect.height();
    if(selectedRect.height()<=1 || selectedRect.width()<= 1){
        return;
    }
    // 设置要添加的颜色及其透明度
    QColor overlayColor(0, 180, 255,128);
    // 在目标图像上绘制选中效果
    // 设置合成模式为叠加模式
    painter.setCompositionMode(QPainter::CompositionMode_Overlay);
    // 色填充整个目标图像

    // QRectF sceneRect = this->sceneRect();
    // painter.fillRect(selectedRect, overlayColor);
    // QRectF sceneRect = selectionRect.boundingRect();

    // this->mapToScene(selectionRect).boundingRect();
    // 矩形区域，填充颜色，叠加模式
    painter.fillRect(selectedRect, overlayColor);

    // 添加设置合成模式为覆盖模式
    painter.setCompositionMode(QPainter::CompositionMode_SourceOver);
    // 矩形边框线绘制
    // QPen(QColor(0, 0, 255), 1)
    QColor selectedColor = QColor(0, 180, 255);;
    //QColor(0, 255, 255);
    // painter.setPen( QPen(QColor(0, 180, 255), 1.5));
     painter.setPen( QPen(selectedColor, 2));
    //给选中的图片画上蓝色边框
    // painter.drawRect(selectedRect);
    painter.drawRect(selectedRect);
}


void CustomGraphicsView::receiveOcrRegionSelected(const QVector<QVector<QPointF>> &boxes){ 
    // qDebug()<<"更新被识别区域.";
    QImage image = getTransformedImage();
    // QPixmap copyPixmap = QPixmap::fromImage(image);
    qreal scale = image.devicePixelRatio();
    // qDebug()<<"### copyPixmap.scale="<<copyPixmap.devicePixelRatio();
    QPainter painter(&image);
    // QColor lightBlueColor(173, 216, 230);
    QPointF topLeftPoint = selectionRect.topLeft() ;
    painter.setPen(QPen(QColor(0, 180, 255), 1.2));
    // 释放每个一维向量的内存
    for (int i = 0; i < boxes.size(); ++i) {
        QVector<QPointF> points = boxes[i];
        for(int k=0;k<points.size();k++){
            points[k] = topLeftPoint + points[k] / scale;
        }
        painter.drawPolygon(points,Qt::OddEvenFill);
    }
    // qDebug()<<"选区绘制完成.";
    isDrawBoxes = true;
    this->updatePixmap(image);
    // ImageTool::showImage(currPixmap.toImage(),"绘制结果");

}
void CustomGraphicsView::dragEnterEvent(QDragEnterEvent *event) {
    // qDebug()<<"dragEnterEvent...";
    if (event->mimeData()->hasUrls()) {
            // 接受拖放操作
            event->acceptProposedAction();
            //event->accept();
    }else{
        event->ignore();
    }

}
void CustomGraphicsView::dragMoveEvent(QDragMoveEvent *event) {
    // qDebug()<<"dragMoveEvent...";
    event->accept();
}

// 用于指定在拖放释放时的行为
void CustomGraphicsView::dropEvent(QDropEvent *event) {
    
    if (event->mimeData()->hasUrls()) {
        QList<QUrl> urlList = event->mimeData()->urls();
        QString imagePath = urlList.first().toLocalFile();
        qDebug()<<"拖拽文件路径:"<<imagePath;
        QFileInfo fileInfo(imagePath);
        QString fileExtension = fileInfo.suffix().toLower();
        if (fileExtension == "jpg" || fileExtension == "jpeg" || fileExtension == "png" || fileExtension == "gif") {
            // 是图片文件
            // 加载并展示图片
            QPixmap pixmap(imagePath);

            if (!pixmap.isNull()) {
                // if(!this->scene()->items().isEmpty()){
                //     this->scene()->removeItem(this->scene()->items().first());
                //     // this->resetMouseState();
                // }
                // bakPixmap = pixmap;
                // QGraphicsPixmapItem *item = new QGraphicsPixmapItem(pixmap);
                this->setProperty("fileName",fileInfo.fileName());
                // this->scene()->addItem(item);
                QImage image = pixmap.toImage();
                // this->setSrcImage(image);
                // this->updatePixmap(pixmap);
                this->receiveImage(image);
                emit signalGraphicsPixmapItemAdded();
                // qDebug()<<"开始识别拖放所得的图片.";
            }
        }
        // event->acceptProposedAction();
    }
}

void CustomGraphicsView::resizeEvent(QResizeEvent *event){
    //窗口大小变化事件
    // Q_UNUSED(event);
    // qDebug()<<"窗口大小变化..";
    // if(this->scene()->items().count()!=0){
    //     QGraphicsPixmapItem* item = dynamic_cast<QGraphicsPixmapItem*>(this->scene()->items().value(0));
    //     //图片适应窗口，会导致图片无法继续放大
    //     this->fitInView(item,Qt::KeepAspectRatio);
    // }
    QGraphicsView::resizeEvent(event);

}
void CustomGraphicsView::receiveImage(const QImage &image){
    // qDebug()<<"接收图片大小："<<image.size()<<",缩放比率："<<image.devicePixelRatio();
    this->scaleValue = 1.0;
    this->angleValue = 0;
    this->srcImage = image;
    // 1. 将 QImage 转为 QPixmap
     QPixmap pixmap = QPixmap::fromImage(image);
    this->updatePixmap(image);
    // this->bakPixmap = pixmap.copy();
    this->m_ocrImageFromSceneSelected = false;
    // this->isDrawBoxes = false;
}


QImage CustomGraphicsView::getTransformedImage(){
    QImage currImage = this->srcImage;
    if(currImage.isNull()){
        return currImage;
    }
    int realAngle = angleValue %  360;
    // qreal ratio = currImage.devicePixelRatio();
    // // 1️⃣ 清理 DPR，确保缩放按照真实像素计算
    // if (ratio != 1.0){
    //     currImage.setDevicePixelRatio(1.0);
    // }
    if(realAngle!=0){
    // }
    // if(this->angleValue!=0 &&  this->angleValue!=360){
        // qDebug()<<"## 旋转了："<<this->angleValue;
        currImage = this->getRotatedImage(currImage,this->angleValue);
        this->oldAngleValue = this->angleValue;
    }
    // getRotatedImage(this->srcImage,this->angleValue);

    // 不要在已有图片图片的基础上缩放，多次缩放会导致图片越来越模糊，每次缩放应该在原图的基础上进行缩放
    // QGraphicsPixmapItem *item = static_cast<QGraphicsPixmapItem *>(scene->items().first());
    // QImage currImage = item->pixmap().toImage();
    // QSize currSize = image.size();
    // image.scaled(newSize,)

    // QSize newSize(currImage.width()*currScale,currImage.height()*currScale);
    int scale10 = qRound(this->scaleValue * 10);
    if(scale10!=10){
        QSize newSize(
            static_cast<int>(currImage.width() * this->scaleValue + 0.5),
            static_cast<int>(currImage.height() * this->scaleValue + 0.5)
            );
        //  QImage targetImage = currImage.scaled(newSize,Qt::IgnoreAspectRatio,Qt::SmoothTransformation);
        currImage = currImage.scaled(newSize, Qt::KeepAspectRatio, Qt::SmoothTransformation);
        this->oldScaleValue = this->scaleValue;
        // qDebug()<<"## 放大了:"<<this->scaleValue;
    }
     // if (ratio != 1.0){
     //        currImage.setDevicePixelRatio(ratio);
     // }
    // qDebug()<<"scalValue="<<this->scaleValue<<", angaleValue="<<this->angleValue;

    return currImage;

}


void CustomGraphicsView::wheelEvent(QWheelEvent *event)
{
    // qDebug()<<"滚动轮...";
    // 检查是否按下了 Ctrl + 滚轮
    // 图像放大、缩小监听
    if(event->modifiers()== Qt::ControlModifier && event->angleDelta().y() != 0 && !(event->modifiers() & Qt::ShiftModifier)){
        // qDebug()<<"ctr+滚轮.";
        // 向前滚动，放大
        if(!this->items().isEmpty()){
            qreal offset = 0;
            if (event->angleDelta().y() > 0) {
                offset = 0.05;
                // scale += 0.2;
            } else if(event->angleDelta().y()<0) {
                offset = -0.05;
                // scale -= 0.2;
            }
            qreal currScale = scaleValue + offset;
            if((currScale<0.05) || currScale>6.0){
                emit signalGraphicsPixmapChangedDescription("缩放已达到极限："+QString::number(qRound(scaleValue*100))+"%");
                event->accept();
                return;
            }
            this->scaleValue = currScale;
            // QImage currImage = this->srcImage;
            // if(this->angleValue!=0){
            //     qDebug()<<"旋转了："<<this->angleValue;
            //     currImage = this->getRotatedImage(this->srcImage,this->angleValue);
            // }
            // QSize newSize(
            //     static_cast<int>(currImage.width() * currScale + 0.5),
            //     static_cast<int>(currImage.height() * currScale + 0.5)
            //     );
            // //  QImage targetImage = currImage.scaled(newSize,Qt::IgnoreAspectRatio,Qt::SmoothTransformation);
            // QImage targetImage = currImage.scaled(newSize, Qt::KeepAspectRatio, Qt::SmoothTransformation);
            QImage targetImage = getTransformedImage();
            // QPixmap pixmap = QPixmap::fromImage(targetImage);
            this->updatePixmap(targetImage);
            QString message = QString("缩放大小：%1% 分辨率：%2 x %3 旋转角度：%4°").arg(qRound(scaleValue*100))
                                  .arg(targetImage.width())
                                  .arg(targetImage.height()).arg(fmod(angleValue, 360));
            emit signalGraphicsPixmapChangedDescription(message);

        }
        // qDebug()<<"scaleValue:"<<this->scaleValue;
        // 锁定视图以防止并发修改
        // view->blockSignals(true);
        // view->scale(scale, scale);
        // view->blockSignals(false);
        event->accept();

    } else if( event->modifiers() == (Qt::ControlModifier | Qt::ShiftModifier) && event->angleDelta().y() != 0)
    {
        // qDebug()<<"ctr+shift+滚轮.";
        if(!imageScene->items().isEmpty()){
            // 忽略滚轮事件，防止滚动条滚动
            //event->ignore();
            // 开始旋转
            if(event->angleDelta().y() > 0){
                this->angleValue -= 1;
            }else if(event->angleDelta().y()<0) {
                this->angleValue += 1;
            }
            QImage targetImage = getTransformedImage();
            // if(this->angleValue!=0){
            //     targetImage = this->getRotatedImage(this->srcImage,this->angleValue);
            // }else{
            //     targetImage = this->srcImage;
            // }
            // QSize newSize(targetImage.width()*this->scaleValue,targetImage.height()*this->scaleValue);
            // targetImage = targetImage.scaled(newSize,Qt::IgnoreAspectRatio,Qt::SmoothTransformation);

           //  QPixmap newPixmap = QPixmap::fromImage(targetImage);
            // scene->items()
            // items.at(0) =
            // item->setPixmap(newPixmap);
            // QGraphicsPixmapItem *newItem = new QGraphicsPixmapItem(newPixmap);
            this->updatePixmap(targetImage);
            //noteLabel->setText("旋转角度："+QString::number(fmod(angle, 360)));

            QString message = QString("缩放大小：%1% 分辨率：%2 x %3 旋转角度：%4°").arg(qRound(scaleValue*100))
                                  .arg(targetImage.width())
                                  .arg(targetImage.height()).arg(fmod(angleValue, 360));

            emit signalGraphicsPixmapChangedDescription(message);
           // QRectF rect = targetImage.rect().toRectF();
            //重新调整大小
            //this->setSceneRect(rect);
            //需要更新，不然显示不全
            //imageScene->update();
            event->accept();
        }
    }else{
        // qDebug()<<"call parent wheelEvent";
        QGraphicsView::wheelEvent(event);
    }
}


QImage CustomGraphicsView::getRotatedImage(
     QImage &originImage,
    int degree)
{
    if (originImage.isNull())
        return QImage();

    QTransform transform;
    transform.rotate(degree);

    // 一次完成旋转 + 扩展画布 + 插值
    return originImage.transformed(
        transform,
        Qt::SmoothTransformation
        );
}

// QImage CustomGraphicsView::getRotatedImage(QImage &originImage,int degree){
//     // 将原点移动到中心
//     QTransform transform;
//     // transform = transform.translate(originImage.width() / 2, originImage.height() / 2);
//     transform = transform.rotate(degree);
//     // 旋转后的矩形大小
//     QRectF rotatedRect = transform.mapRect(originImage.rect());
//     QSize rotatedSize = rotatedRect.size().toSize();
//     // qDebug()<<"rotateSize:"<<rotatedSize;
//     // 创建一个QPainter对象，并将其关联到当前窗口
//     //图像旋转后，大小会发生改变
//     QImage targetImage = originImage.transformed(transform,Qt::SmoothTransformation);
//     //qDebug()<<"targetImage size:"<<targetImage.size();
//     QPainter painter;
//     // 绘制之前，要确保图片具有一定大小，不然会报错
//     QImage image(rotatedSize, this->srcImage.format());
//     painter.begin(&image);
//     // 填充白色
//     painter.fillRect(image.rect(), Qt::white);
//     // 绘制新的内容
//     painter.setPen(Qt::black);
//     //painter.setFont(QFont("Arial", 20));
//     // painter.drawText(image.rect(), Qt::AlignCenter, "Dynamic Image");
//     painter.drawImage(0, 0, targetImage);
//     painter.end();
//     return image;
//     // return targetImage;
// }




QPixmap CustomGraphicsView::getCurrPixmap(){
    if(!imageScene->items().isEmpty()){
        // 打开文件选择器
       QGraphicsPixmapItem *item = static_cast<QGraphicsPixmapItem *>(imageScene->items().first());
        return item->pixmap();

    }
    return QPixmap();
}

QImage CustomGraphicsView::getCurrImage(){
    QPixmap pixmap = getCurrPixmap();
    QImage img = pixmap.toImage();
    img.setDevicePixelRatio(pixmap.devicePixelRatio());
    return img;
}


qreal CustomGraphicsView::getImageEvaluatedScaleRatio(const QImage &img)
{
    // 确保使用真实像素（OCR 前已 setDevicePixelRatio(1)）
    int shortSide = qMin(img.width(), img.height());
    // 极小图直接不放大，OCR 效果不稳定
    if (shortSide > 800) {
        return 1.0;
    }else if(shortSide>600){
        return 1.2;
    }else if(shortSide>400){
        return 1.3;
    }else if(shortSide>200){
        return 1.4;
    }else{
        return 1.5;
    }
}


QImage CustomGraphicsView::preprocessForOcr(const QImage &img) {
    QImage grayImage = img.convertToFormat(QImage::Format_Grayscale8);
    // qDebug()<<"grayImage ratio:"<<grayImage.devicePixelRatio()<<",size="<<grayImage.size();
    // grayImage.setDevicePixelRatio(1);
    // qDebug()<<"grayImage ratio:"<<grayImage.devicePixelRatio()<<",size="<<grayImage.size();
    // int shortSide = qMin(grayImage.width(), grayImage.height());
    // qreal scale = 1.0;
    // qreal currOcrScaleRatio = 1.0;
    // if (shortSide < 1200) {
    //     qreal estimatedCharHeight = shortSide / 20.0;
    //     scale = qBound(1.0, 32.0 / estimatedCharHeight, 2.0);
    // }
    // qreal scale =  getImageEvaluatedScaleRatio(img);
    // qDebug()<<"scale="<<scale;
    // if (scale > 1.0) {
    //     grayImage = grayImage.scaled(
    //         grayImage.size() * scale,
    //         Qt::KeepAspectRatio,
    //         Qt::SmoothTransformation
    //         );
    // }
    return grayImage;
}


void CustomGraphicsView::updatePixmap(const QImage &image){
    // qDebug() << "执行updatePixmap...";
    QPixmap safePixmap = QPixmap::fromImage(image);

    // QPixmap safePixmap = pixmap.copy();

    // 删除旧的图片
    if(!this->items().isEmpty()){
        QGraphicsItem *oldImage = this->items().first();
        this->imageScene->removeItem(oldImage);
        delete oldImage;
    }
    // 添加到 scene
    QGraphicsPixmapItem *item = new QGraphicsPixmapItem(safePixmap);
    imageScene->addItem(item);
    // imageScene->update();
    // 重置鼠标状态
    this->resetMouseState();
}



