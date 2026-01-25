

#include "mainwindow.h"
#include "screencapture.h"
//#include "capturescreen.h"
#include <QProcessEnvironment>
#include <QMessageBox>
#include<QDebug>
#include <iostream>
#include<string>
#include <QBuffer>
using namespace std;
#include "logspace.h"
#define PY_SSIZE_T_CLEAN
// #include "configmanager.h"
#include<QImageReader>
#include<QStandardPaths>
#include "apppaths.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    if (!QSystemTrayIcon::isSystemTrayAvailable()) {
        qWarning("系统托盘不可用！");
    }
    QApplication::setQuitOnLastWindowClosed(false); // 关闭窗口不退出程序
    LogSpace::enableLogFileOutput();
    // QByteArray tessdataPath = (tessdataDir + "/tessdata").toUtf8();
    QByteArray tessdataPath = (QCoreApplication::applicationDirPath() + "/tessdata").toUtf8();
	// qDebug() << "tessdataDir:" << QCoreApplication::applicationDirPath() +"/tessdata";
    qputenv("TESSDATA_PREFIX", tessdataPath);

    // 打印当前环境变量，用于验证
    //qDebug() << "TESSDATA_PREFIX:" << QProcessEnvironment::systemEnvironment().value("TESSDATA_PREFIX");
    MainWindow window;
    QIcon icon(":/icons/app.ico");
    // 设置应用程序窗口的图标
    app.setWindowIcon(icon);
    window.show();
    // 在需要显示错误信息的地方调用以下代码
    // QMessageBox::critical(nullptr, "错误提示", "程序发生一个错误，错误原因请查看日志文件.");
    int code = app.exec();
    qInfo()<<"程序终止, code:"<<code;
    return code;
}

