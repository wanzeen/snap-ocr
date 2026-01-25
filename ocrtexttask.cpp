#include "ocrtexttask.h"
#include "globalsignals.h"
#include <QPointF>
OcrTextTask::OcrTextTask(Pix* srcPix){
    this->pix = srcPix;
}

void OcrTextTask::run() {
    // 这里执行耗时操作
    QString content;
    bool isOk = readImageText(this->pix,content);
    int code = isOk?MessageCode::OCR_OK:MessageCode::OCR_ERR;
    GlobalSignals::instance()->sendMessageResult(content,code);
    // qDebug()<<"OCR识别已处理，消息编码："<<code;
}

/*
bool OcrTextTask::readImageText(Pix *pix,QString &result){
    //tesseract::TessBaseAPI *api = new tesseract::TessBaseAPI();
    tesseract::TessBaseAPI api;
    //Initialize tesseract-ocr with English, without specifying tessdata path
    //const char *datapath = "./tessdata";
    if (api.Init(NULL, "chi_sim+eng",tesseract::OEM_LSTM_ONLY)) {
        result = "无法初始化OCR LSTM引擎，请查看训练数据集文件tessdata是否存在.";
        qDebug()<<result;
        return false;
    }
    api.SetImage(pix);
    char *outText  = api.GetUTF8Text();
    result = QString::fromUtf8(outText);
    api.ClearAdaptiveClassifier();
    api.ClearPersistentCache();
    api.Clear();
    api.End();
    delete [] outText;
    pixDestroy(&pix);
    return true;
}
*/


bool OcrTextTask::readImageText(Pix *srcPix,QString &result){
    // const char *imgFile = "D:/User/Qt/QtProject/images/lay_word.png";
    //D:/User/Qt/QtProject/images/inclined_letter2.png
    // Pix *image = pixRead(imgFile);
    bool state = false;
    tesseract::TessBaseAPI *api = new tesseract::TessBaseAPI();
    api->Init(NULL, "chi_sim+eng");
    api->SetImage(srcPix);
    //api->Recognize(0);
    //api->SetVariable("debug_file", "tesseract_debug.log");
    api->Recognize(0);
    tesseract::ResultIterator* ri = api->GetIterator();
    tesseract::PageIteratorLevel level = tesseract::RIL_TEXTLINE;
    //  QVector<QVector<QPointF>> *regionsPtr =  new QVector<QVector<QPointF>>();
    QVector<QVector<QPointF>> regions;
    if (ri != 0) {
        do {
            const char* word = ri->GetUTF8Text(level);
            // float conf = ri->Confidence(level);
            int left=0, top=0, right=0, bottom=0;
            bool isValidBox = ri->BoundingBox(level, &left, &top, &right, &bottom);
            float conf = ri->Confidence(level);  // ✅ 获取置信度
           
            if(isValidBox){
                QVector<QPointF> points;
                // 左上角
                points.append(QPointF(left, top));
                // 右上角
                points.append(QPointF(right, top));
                // 右下角
                points.append(QPointF(right, bottom));
                // 左下角
                points.append(QPointF(left, bottom));
                regions.append(points);
            }
            if (word) {
                result += QString::fromUtf8(word) + "\n";
                // qDebug() << "conf:" << conf<<",content:"<< QString::fromUtf8(word);
                delete[] word;
            }
        } while (ri->Next(level));
        state = true;
    }else{
        result = "未识别到有效内容";
        state =  false;
    }
    api->End();
    delete api;
    GlobalSignals::instance()->sendOcrRegionSelected(regions);
    return state;
}

