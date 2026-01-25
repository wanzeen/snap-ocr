#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QFontMetrics>
#include <QDebug>
#include <QGraphicsScene>
#include <QGraphicsView>

#include <QGuiApplication>
#include <QImageWriter>
#include <QScreen>
#include <QWidget>
#include <QMouseEvent>
#include <QPlainTextEdit>
#include <QVBoxLayout>
#include <QTimer>
#include <QPixmap>
#include <QImage>
#include <tesseract/baseapi.h>
#include <leptonica/allheaders.h>
#include <QMimeData>
#include <QClipboard>
#include <QApplication>
#include <QGraphicsPixmapItem>
#include <QTransform>
#include <QWheelEvent>
#include <QGraphicsItem>
#include <QLabel>
#include <QThreadPool>
#include <QFuture>
#include <QMainWindow>
#include <QFileDialog>
#include "screencapture.h"
#include "customgraphicsview.h"
#include <QQueue>
#include <QAtomicInt>
#include <QToolBar>
#include <QSplitter>
#include "configmanager.h"
#include "notification.h"
#include <QSystemTrayIcon>
#include <QMessageBox>
#include "preferencedialog.h"
QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public slots:
    // 完成文本识别, code=0 识别成功，code=1 识别出错
    void receiveMessageResult(QString content,int code);
    // 收到截屏图片
    // void receiveScreenCapture(QPixmap caturePixmap);
    void receiveScreenCapture(const QImage &selectedImage);

    // 截屏取消事件
    void receiveCaptureCancel();
    // 全局键盘事件
    void receiveGlobalSignalKeyEvent(int eventType);
    // 设置选中事件
    void receivePreferenceCheckBoxChanged(bool state);
    // 图像选中
    void receiveGraphicsViewSelected(const QImage &selectedImage);
    // 图像添加
    void receiveGraphicsPixmapItemAdded();
    // 图像状态改变
    void receivePixmapChangedDescription(QString description);
    void showChineseContextMenu(const QPoint& pos);
    void receiveSavedPreferenceSetting(const Notification &msg);


public:
    MainWindow(QWidget *parent = nullptr);
    // 释放资源
    ~MainWindow();
    // 工具栏初始化
    void initMenuTool(QToolBar &customToolBar);
    // 图片显示区初始化
    void initImageView(CustomGraphicsView *customImageView);
    // 文本显示区初始化
    void initTextEdit(QPlainTextEdit *customEdit);
    void initTextOperateButtons(QHBoxLayout *customTextOperateLayout);
    // 全局键盘事件
    void initGlobalKeyEvent();
    // 设置加载
    void refreshSettingConfigContext();
    // 设置按钮事件
    void onPreferenceClicked();

    // 文本识别内容格式化显示
    QString ocrTextFormat(QString content);

    // ********** 事件处理函数 **********
    // 图像模式切换
    // void onImageModeClicked();
    // 打开图片事件
    void onOpenButtonClicked();
    // 保存图片
    void onSaveButtonClicked();
    // 复制图片
    void onCopyImageClicked();
    // 截屏操作
    void onCaptureButtonClicked();
    //键盘事件监听
    void keyPressEvent(QKeyEvent *event);
    // 提交OCR处理
    void onPixmapOcrClicked();
    // 普通函数
    // 添加OCR线程文本处理
    void addOrcTextTask(const QImage &selectedImage);
    // 获取灰度化、调整大小后的图片
    // QPixmap getAdjustedPixmap(QPixmap &pixmap);
    // 识别图片
    // QString readImageText(QPixmap pixmap);
    //void paintEvent(QPaintEvent *event) override;
    //文本选中事件
    void handleTextSelectionChanged();
    //文本改变事件
    void handleTextChanged();
    //复制已选文本
    void onCopyTextClicked();
    // 帮助
    void onHelpClicked();
    // 关于
    void onAboutClicked();
    // 粘贴图片
    void onPasteImageClicked();
    void initLabel(QLabel& label);
    void onWindowLayoutButtonClicked(int id);
    void initTextNote(QLabel *customNoteLabel);
    QString removeBlankLines(const QString& content);
    //void showStatus(const QString& msg, int type);
    // MainWindow.cpp
    void showNotify(const QString& msg, NotifyType type = NotifyType::Normal);
	void initTrayIcon();
    void iconActivated(QSystemTrayIcon::ActivationReason reason);
protected:
    QSize getMinImageViewSize();
    // 主体窗口默认大小
    QSize getDefaultSize();
    QSize getMinTextEditSize();
    // 辅助函数：提取并保留快捷键
    QString getShortcutText(const QString& original);
    void showTrayTip();
    void closeEvent(QCloseEvent* event) override;
private:
	QSystemTrayIcon* trayIcon;
    // 设置信息
    // PreferenceInfo preferenceInfo;
    // 编辑信息
    // PreferenceInfo tempPreferenceInfo;
    QSplitter* up_splitter = nullptr;
    PreferenceDialog* preferenceDialog = nullptr;
    QDialog *up_aboutDialog = nullptr;
    ScreenCapture* screenCapture = nullptr;
    ConfigManager configManager;
    QToolBar toolBar;
    // 菜单栏

    // 截屏OCR(Ctr+P)
    QAction captureAction;
    // 切换模式：锁定图像
    QAction imageModeAction;
    // 粘贴图片
    QAction pasteImageAction;
    // 识别(Ctr+Enter)
    QAction ocrAction;
    // 保存(Ctr+S)
    QAction saveAction;
    // 打开(Ctr+O)
    QAction openAction;
    // 复制图片(Ctr+Shift+C)
    QAction copyImageAction;
    // 偏好设置
    QAction preferenceAction;
    // 关于
    QAction aboutAction;

    // 偏好设置
    QAction helpAction;

    // 复制文本
    QPushButton* up_copyTextBtn;
    // 粘贴并识别图片
    QPushButton* up_captureBtn;

    // 创建一个QAtomicInt对象
    int taskCount = 0;
    
    // QPixmap windowPixmap;
    // QPainter painter;
    // 提示标签
    QLabel* up_noteLabel;
    // 创建一个线程池
    QThreadPool threadPool;
    //文本显示区
    // QPlainTextEdit edit;
    QPlainTextEdit* up_edit;

    // 图片显示区
    //CustomGraphicsView imageView ;
    CustomGraphicsView* bp_imageView;

    // 全局垂直布局
    QVBoxLayout *lp_centralLayout;
    // 图片视图、文本框视图布局水平
    //QHBoxLayout imageTextViewLayout;

    // 截屏
   //ScreenCapture screen;
    // 当前组件
    QWidget* up_centralWidget;
    // 分裂条
    //QSplitter splitter;
    //QSplitter* up_splitter;  // 只是指针，对象由Qt管理

    // QWidget editWidget;
    // 文本显示区
    //QVBoxLayout textViewLayout;
    // 文本下方按钮区
    QHBoxLayout *up_textOperateLayout;

    // 线程池最大线程数量
    const int MAX_THREAD_COUNT = 3;
    // Ui::MainWindow *ui;

};

#endif // MAINWINDOW_H
