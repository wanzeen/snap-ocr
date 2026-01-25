#ifndef OCRTEXTTASK_H
#define OCRTEXTTASK_H

#include <QRunnable>
#include <tesseract/baseapi.h>
#include <leptonica/allheaders.h>
#include <QDebug>

class OcrTextTask:public QRunnable
{

public:
    OcrTextTask(Pix* pix);
    void run() override;
    bool readImageText(Pix *pix,QString &result);
    ~OcrTextTask() {
        if (pix) {
            // qDebug() << "释放pix..";
            pixDestroy(&pix);  // 任务结束时自动释放
            pix = nullptr;
        }
    }
private:
    Pix *pix;
};

#endif // OCRTEXTTASK_H
