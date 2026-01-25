#include "mainwindow.h"
#include <QPushButton>
#include <QVBoxLayout>
#include <QWidget>
#include <QLabel>
#include <QHBoxLayout>
#include "screencapture.h"
#include <QFuture>
#include <QShortcut>
#include <QRadioButton>
#include <QCheckBox>
#include <QJsonDocument>
#include <QScrollBar>
#include "winhookwidget.h"
#include "globalsignals.h"
#include "imagetool.h"
#include <QSplitter>
#include <QButtonGroup>
#include "ocrtexttask.h"
#include <QMenuBar>    // 添加这行
#include <QLineEdit>
//#include <QStandardPaths>
#include <QtCore/QStandardPaths>
#include <QStatusBar>
#include "apppaths.h"
//#include <QtWidgets/QLineEdit>


MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    threadPool.setMaxThreadCount(MAX_THREAD_COUNT);

    setAcceptDrops(true);
    // qDebug()<<"初始化主窗体.";
    // setWindowFlags(windowFlags() | Qt::WindowStaysOnTopHint);
    // setAttribute(Qt::WA_Hover);
    // setAttribute(Qt::WA_TranslucentBackground);
    this->setWindowTitle("SnapOCR");
    // menuBar()->setVisible(false);
    menuBar()->hide();
    setMenuBar(nullptr);

    // 创建一个QIcon对象，用于表示应用程序图标
    QIcon icon(":/icons/app.ico");

    // 设置应用程序窗口的图标
    this->setWindowIcon(icon);

    up_centralWidget = new QWidget();
    lp_centralLayout = new QVBoxLayout();
    // centralLayout->removeItem();
    // 中央组件, lp_centralLayout 的父对象
    up_centralWidget->setLayout(lp_centralLayout);
    
    // 创建控件但不存储指针
    up_splitter = new QSplitter();
    up_splitter->setObjectName(ConfigNames::windowLayoutType);

    bp_imageView = new CustomGraphicsView(up_splitter);
    up_edit = new QPlainTextEdit(up_splitter);
    up_edit->setContextMenuPolicy(Qt::CustomContextMenu);
    connect(up_edit, &QPlainTextEdit::customContextMenuRequested,this, &MainWindow::showChineseContextMenu);


    bp_imageView->setStyleSheet("border: 1px solid #cccccc; border-radius: 2px;");
    up_edit->setStyleSheet("border: 1px solid #cccccc; border-radius: 2px;");
    up_splitter->setHandleWidth(4);  // 稍宽的分隔条

//    splitter->setStyleSheet(R"(
//    QSplitter::handle {
//        background: #c0c0c0;  /* 灰色背景 */
//        border: 1px solid #a0a0a0;  /* 边框 */
//    }
//    
//    QSplitter::handle:hover {
//        background: #909090;  /* 悬停时变色 */
//    }
//)");

    QSize size = getDefaultSize();
    // qDebug() << "默认大小：" << size;
    QSize imageSize(
        qRound(size.width() * 0.6),
        size.height()
    );
    QSize editSize(
        qRound(size.width() * 0.4),
        size.height()
    );
    qDebug() << "默认 image=" << imageSize << ",edit=" << editSize;
    // 图像视图
    bp_imageView->setMinimumSize(imageSize);
    initImageView(bp_imageView);
    up_splitter->addWidget(bp_imageView);


    // 文本框
    up_edit->setMinimumSize(editSize);
    initTextEdit(up_edit);
    up_splitter->addWidget(up_edit);

    // 给分隔条设置提示
    for (int i = 1; i < up_splitter->count(); ++i) {
        QSplitterHandle* handle = up_splitter->handle(i);
        if (handle) {
            handle->setToolTip("拖拽可调整布局");
        }
    }
    this->setCentralWidget(up_centralWidget);

    // 避免重复使用时无法通过if判断出现错误
    // captureScreen = nullptr;
    initMenuTool(toolBar);

    //添加工具栏到窗口顶部
    this->addToolBar(Qt::TopToolBarArea,&toolBar);
    // imageTextViewLayout.addWidget(&splitter);

    // imageTextViewLayout.addWidget(&edit);
    // splitter.setLayout(&imageTextViewLayout);
    // // centralLayout 成为 splitter 的父对象
    lp_centralLayout->addWidget(up_splitter,1);

    // lp_centralLayout->.addLayout(&imageTextViewLayout);
    up_textOperateLayout = new QHBoxLayout();
    initTextOperateButtons(up_textOperateLayout);
    lp_centralLayout->addLayout(up_textOperateLayout);

    // lp_centralLayout->setContentsMargins(0, 0, 0, 0);
    // textViewLayout.setContentsMargins(0,0,0,0);
    statusBar()->hide();
    up_noteLabel = new QLabel();
    initTextNote(up_noteLabel);
    QHBoxLayout* textViewLayout = new QHBoxLayout();
    textViewLayout->addWidget(up_noteLabel);
    lp_centralLayout->addLayout(textViewLayout);

         // 移除默认的消息显示区域
    //statusBar()->clearMessage();
    // 添加到状态栏左侧
    //statusBar()->addWidget(up_noteLabel, 1);  // 1 = 拉伸因子
    // textOperateLayout.addWidget(&customNoteLabel);

    this->refreshSettingConfigContext();
    // 键盘事件,会添加到 centralLayout 中
    initTrayIcon();
    initGlobalKeyEvent();
    // 设置线程池的最大线程数
    // threadPool = new QThreadPool();
    // qDebug()<<"创建线程池，最大线程数量："<<MAX_THREAD_COUNT;
	// showNotify("程序已启动");
}



void MainWindow::initGlobalKeyEvent(){
   
#ifdef Q_OS_WIN
    WinHookWidget *hook = new WinHookWidget(this);
    lp_centralLayout->addWidget(hook);
    // GlobalSignals *instance =  GlobalSignals::instance();
    connect(GlobalSignals::instance(),&GlobalSignals::globalSignalKeyEvent,this,&MainWindow::receiveGlobalSignalKeyEvent);
#endif
}

//void MainWindow::showNotify(const QString& msg, Notify::Type type) {
    //switch (type) {
    //case Notify::Success:
    //    statusBar()->setStyleSheet("color: green;");
    //    statusBar()->showMessage("✓ " + msg);
    //    break;
    //case Notify::Error:
    //    statusBar()->setStyleSheet("color: red;");
    //    statusBar()->showMessage("✗ " + msg);
    //    break;
    //case Notify::Warning:
    //    statusBar()->setStyleSheet("color: orange;");
    //    statusBar()->showMessage("⚠ " + msg);
    //    break;
    //case Notify::Processing:
    //    statusBar()->setStyleSheet("color: blue;");
    //    statusBar()->showMessage("⌛ " + msg);
    //    break;
    //default: // Notify::Normal
    //    statusBar()->setStyleSheet("");
    //    statusBar()->showMessage(msg);
    //}
//}
    void MainWindow::showNotify(const QString & msg, NotifyType type ) {
        QString style = "border-top: 1px solid #ccc; padding: 3px 8px; font-size: 10pt;";
        QString icon = "";
        switch (type) {
        case NotifyType::Success:
            // style += "color: #4A90E2"; // #2E7D32; #2C7BB6;#1E90FF; #1565C0
			icon = "✓ ";
            // up_noteLabel->setText("✓ " + msg);
            break;
        case NotifyType::Error:
            style += "color: #C62828;";
			icon = "× ";
            // up_noteLabel->setText("× " + msg);
            break;
        case NotifyType::Warning:
            style += "color: #EF6C00;";
			icon = "! ";
            // up_noteLabel->setText("! " + msg);
            break;
        case NotifyType::Processing:
            // style += "color:  #7BAFD4;"; // #1565C0; #4682B4；#5F9EA0
            if (msg.contains("正在") || msg.contains("处理中") ||
                msg.contains("...") || msg.endsWith("…")) {
                icon = "";
            }
            else {
				icon = "• ";
            }
            // up_noteLabel->setText("• " + msg);
            break;
        default:
            style += "color: #616161;";
            // up_noteLabel->setText(msg);
			icon = "";
        }
        up_noteLabel->setText(icon + msg);
        up_noteLabel->setStyleSheet(style);
    }

    void MainWindow::initTrayIcon() {
        // 创建托盘图标
        trayIcon = new QSystemTrayIcon(this);
        trayIcon->setIcon(QIcon(":/icons/app.ico")); // 使用资源图标
        trayIcon->setToolTip("SnapOCR");

        // 创建托盘菜单
        QMenu* trayMenu = new QMenu(this);
        QAction* restoreAction = new QAction("显示主窗口", trayMenu);
        QAction* quitAction = new QAction("退出程序", trayMenu);

        trayMenu->addAction(restoreAction);
        trayMenu->addSeparator();
        trayMenu->addAction(quitAction);

        trayIcon->setContextMenu(trayMenu);
        trayIcon->show(); // 显示托盘图标

        // 信号连接
        connect(restoreAction, &QAction::triggered, this, &MainWindow::showNormal);
        // connect(quitAction, &QAction::triggered, qApp, &QApplication::quit);
        connect(trayIcon, &QSystemTrayIcon::activated, this, &MainWindow::iconActivated);
        connect(quitAction, &QAction::triggered, this, [=]() {
            trayIcon->hide();           // 隐藏托盘图标
            trayIcon->deleteLater();    // 删除托盘对象
            qApp->quit();               // 退出事件循环
            });

    }

void MainWindow::showChineseContextMenu(const QPoint& pos) {
    QMenu* menu = up_edit->createStandardContextMenu();

    // 简单的翻译逻辑
    auto actions = menu->actions();
    for (auto action : actions) {
        QString text = action->text();
        // qDebug() << "text=" << text;
        QString shortcut = getShortcutText(text);
        if (text.contains("Undo")) action->setText("撤销"+shortcut);
        else if (text.contains("Redo")) action->setText("重做" + shortcut);
        else if (text.contains("Cut") || text.contains("Cu&t")) action->setText("剪切" + shortcut);
        else if (text.contains("Copy")) action->setText("复制" + shortcut);
        else if (text.contains("Paste")) action->setText("粘贴" + shortcut);
        else if (text.contains("Delete")) action->setText("删除" + shortcut);
        else if (text.contains("Select All")) action->setText("全选" + shortcut);
    }

    menu->exec(up_edit->mapToGlobal(pos));
    delete menu;  // 重要！
}

void MainWindow::receiveSavedPreferenceSetting(const Notification& info) {
    refreshSettingConfigContext();
    showNotify(info.message, info.type);
}


// 辅助函数：提取并保留快捷键
QString MainWindow::getShortcutText(const QString& original) {
    int tabIndex = original.indexOf('\t');
    if (tabIndex != -1) {
        return original.mid(tabIndex);  // 返回 '\t' 后的部分
    }
    return "";
}

void MainWindow::receiveGlobalSignalKeyEvent(int eventType){
    if(eventType==1){
        onCaptureButtonClicked();
    }
}
QSize MainWindow::getMinTextEditSize(){
    //QFont font("Arial", 12);
    QFontMetrics fontMetrics(this->font());
    //int charWidth = fontMetrics.horizontalAdvance('H');
    //qDebug()<<"charWidht:"<<charWidth;
    QSize size = fontMetrics.size(Qt::TextSingleLine,"中");

    qDebug()<<"字体大小 w："<<size.width()<<", h:"<<size.height();
    int areaWidth = size.width() * 20;
    int areaHeight = size.height() * 14;
     qDebug() << "初始化文本区大小 w:" << areaWidth << ",h:" << areaHeight;
    return QSize(areaWidth,areaHeight);
}

QSize MainWindow::getDefaultSize() {
    QFontMetrics fontMetrics(this->font());
    QSize size = fontMetrics.size(Qt::TextSingleLine, "中");
    qDebug() << "size=" << size;
    return QSize(size.width() * 48, size.height() * 20);
}

QSize MainWindow::getMinImageViewSize(){
    //QFont font("Arial", 12);
    QFontMetrics fontMetrics(this->font());
    //int charWidth = fontMetrics.horizontalAdvance('H');
    //qDebug()<<"charWidht:"<<charWidth;
    QSize size = fontMetrics.size(Qt::TextSingleLine,"中");
    //qDebug()<<"size--w:"<<size.width()<<", h:"<<size.height();
    int areaWidth = size.width() * 24;
    int areaHeight = size.height() * 14;
    qDebug() << "初始化图像区大小 w:" << areaWidth << ",h:" << areaHeight;

    // qDebug() << "image areaWidth=" << areaWidth << "," << areaHeight;
    return QSize(areaWidth,areaHeight);
    //qDebug()<<"areaSize:"<<areaWidth<<", h:"<<areaHeight;
}

void MainWindow::initMenuTool(QToolBar &customToolBar){
    // qDebug()<<"初始化窗体菜单.";
    ocrAction.setText("识别(En)");
    ocrAction.setToolTip("识别当前图像区，快捷键【Ctr + Enter】");
    //ocrAction.setIcon()
    // ocrAction = new QAction("文本识别(En)");
    // pasteImageAction = new QAction("粘贴图片(V)");
    pasteImageAction.setText(tr("粘贴(V)"));
    pasteImageAction.setToolTip(tr("粘贴来自剪贴板的图片到图像区，快捷键【Ctr+V】"));

    // openAction = new QAction("打开(O)");
    openAction.setText(tr("打开(O)"));
    openAction.setToolTip(tr("打开图片文件到图像区"));


    copyImageAction.setText(tr("复制(Shi+C)"));
    copyImageAction.setToolTip(tr("复制图片到剪切板，快捷键【Ctr+Shift+C】"));


    saveAction.setText(tr("保存(S)"));
    saveAction.setToolTip(tr("保存图像区内容到本地文件，快捷键【Ctr+S】"));

    // preferenceAction = new QAction("设置");
    preferenceAction.setText(tr("设置"));
    preferenceAction.setToolTip(tr("设置个人使用偏好"));

    helpAction.setText(tr("帮助"));
    aboutAction.setText(tr("关于"));

    // aboutAction = new QAction("关于");
    // toolBar->addAction(captureAction);
    // customToolBar.addAction(&imageModeAction);
    customToolBar.addAction(&ocrAction);
    customToolBar.addAction(&pasteImageAction);
    customToolBar.addAction(&openAction);
    customToolBar.addAction(&copyImageAction);
    customToolBar.addAction(&saveAction);
    customToolBar.addAction(&preferenceAction);
    customToolBar.addAction(&helpAction);
    customToolBar.addAction(&aboutAction);

    //绑定事件
    // QObject::connect(captureAction, &QAction::triggered, this, &MainWindow::onCaptureButtonClicked);
    // 粘贴图片
    // QObject::connect(&imageModeAction, &QAction::triggered, this, &MainWindow::onImageModeClicked);
    QObject::connect(&pasteImageAction, &QAction::triggered, this, &MainWindow::onPasteImageClicked);
    QObject::connect(&ocrAction, &QAction::triggered, this, &MainWindow::onPixmapOcrClicked);
    QObject::connect(&openAction, &QAction::triggered, this, &MainWindow::onOpenButtonClicked);
    QObject::connect(&saveAction, &QAction::triggered, this, &MainWindow::onSaveButtonClicked);
    QObject::connect(&copyImageAction, &QAction::triggered, this, &MainWindow::onCopyImageClicked);
    QObject::connect(&preferenceAction, &QAction::triggered, this, &MainWindow::onPreferenceClicked);
     QObject::connect(&helpAction, &QAction::triggered, this, &MainWindow::onHelpClicked);
    QObject::connect(&aboutAction, &QAction::triggered, this, &MainWindow::onAboutClicked);
}
// void MainWindow::onImageModeClicked() {
//     // 切换状态
//     if (imageModeAction.isChecked()) {
//         bp_imageView->setImageMode(1);
//         qDebug() << "状态：选中";
//     } else {
//         bp_imageView->setImageMode(0);
//         qDebug() << "状态：取消";
//     }
// }

void MainWindow::initImageView(CustomGraphicsView *customImageView){
    // qDebug()<<"初始化图像显示区.";
    // 创建一个 QGraphicsView 对象
    // imageView = new CustomGraphicsView();
    // customImageView->setMinimumSize(getMinImageViewSize());
    // QHBoxLayout *captureLayout = new QHBoxLayout();
    // captureLayout->addWidget(imageView);
    //添加：图片显示区
    // centralLayout->addLayout(captureLayout);

    // 识别完成事件
    // GlobalSignals* instance = GlobalSignals::instance();
    connect(GlobalSignals::instance(), &GlobalSignals::signalMessageResult, this, &MainWindow::receiveMessageResult, Qt::QueuedConnection);

    //消息传递：图片选中
    connect(customImageView,&CustomGraphicsView::signalGraphicsViewSelected,this,&MainWindow::receiveGraphicsViewSelected);
    connect(customImageView,&CustomGraphicsView::signalGraphicsPixmapItemAdded,this,&MainWindow::receiveGraphicsPixmapItemAdded);
    connect(customImageView,&CustomGraphicsView::signalGraphicsPixmapChangedDescription,this,&MainWindow::receivePixmapChangedDescription);
    // GlobalSignals *instance =  GlobalSignals::instance();
    connect(GlobalSignals::instance(),&GlobalSignals::signalOcrRegionSelected,customImageView,&CustomGraphicsView::receiveOcrRegionSelected, Qt::QueuedConnection);

}
void MainWindow::receivePixmapChangedDescription(QString description){
    //up_noteLabel->setText(description);
    showNotify(description);
}
void MainWindow::onPreferenceClicked() {
    if (!preferenceDialog) {
        preferenceDialog = new PreferenceDialog(this);
        connect(preferenceDialog, &PreferenceDialog::savedPreferenceSettings,this, &MainWindow::receiveSavedPreferenceSetting);
        connect(preferenceDialog, &QObject::destroyed, this, [this]() {
            preferenceDialog = nullptr;
            });
    }
    preferenceDialog->show();
    preferenceDialog->raise();
    preferenceDialog->activateWindow();
}
void MainWindow::receivePreferenceCheckBoxChanged(bool state){
    // 获取发送信号的复选框对象
    QCheckBox *senderCheckBox = qobject_cast<QCheckBox*>(sender());
    QString name = senderCheckBox->property("id").toString();
    ConfigNames::set(name,state?1:0);
    // qDebug()<<"check box name="<<name<<",state="<<state;
}

void MainWindow::refreshSettingConfigContext(){
    QSplitter* splitter = findChild<QSplitter*>(ConfigNames::windowLayoutType);
    // 布局方式
    if (splitter) {
        if (ConfigNames::get(ConfigNames::windowLayoutType, 1) == 1) {
            splitter->setOrientation(Qt::Horizontal);
        }
        else {
            splitter->setOrientation(Qt::Vertical);
        }
    }
}


void MainWindow::initTextEdit(QPlainTextEdit *customEdit){
    // edit = new QPlainTextEdit();
    //设置：文本框尺寸
    // customEdit->setMinimumSize(getMinTextEditSize());
    customEdit->setPlaceholderText("识别结果");
    QPalette p = customEdit->palette();
    p.setColor(QPalette::Highlight, QColor("#3399FF"));         // 设置选中背景色
    p.setColor(QPalette::HighlightedText, Qt::white);  // 设置选中文本颜色
    customEdit->setPalette(p);

    //事件：文本选中状态改变
    connect(customEdit, &QPlainTextEdit::selectionChanged, this, &MainWindow::handleTextSelectionChanged);
    // 文本改变
    connect(customEdit, &QPlainTextEdit::textChanged, this, &MainWindow::handleTextChanged);

}

// 文本显示区初始化
void MainWindow::initTextOperateButtons(QHBoxLayout *customTextOperateLayout){

    // 添加：文本显示框
    // centralLayout->addWidget(edit);
    // customTextViewLayout.addWidget(&edit);
    up_copyTextBtn = new QPushButton("复制已选文本");
    // up_copyTextBtn->setText("复制已选文本");
    up_captureBtn = new QPushButton("截屏(PrtSc)");
    // up_captureBtn->setText("截屏(PrtSc)");
    // customTextOperateLayout.setAlignment(Qt::AlignCenter);
    customTextOperateLayout->addWidget(up_captureBtn);
    customTextOperateLayout->addWidget(up_copyTextBtn);

    up_captureBtn->setMinimumWidth(80);
    up_captureBtn->setMaximumWidth(160);
    up_copyTextBtn->setMinimumWidth(80);
    up_copyTextBtn->setMaximumWidth(160);


    // 添加：操作按钮
    // customTextViewLayout.addLayout(&textOperateLayout);
    // centralLayout->addLayout(textOperateLayout);

    up_copyTextBtn->setEnabled(false);

    //事件：复制文本按钮
    QObject::connect(up_copyTextBtn, &QPushButton::clicked, this, &MainWindow::onCopyTextClicked);
    //事件：截屏按钮
    //QObject::connect(captureBtn, &QPushButton::clicked, this, &MainWindow::onPasteImageClicked);
    QObject::connect(up_captureBtn, &QPushButton::clicked, this, &MainWindow::onCaptureButtonClicked);
}

void MainWindow::initTextNote(QLabel *customNoteLabel){

    // noteLabel = new QLabel("");
    customNoteLabel->setAlignment(Qt::AlignCenter);

    QFont font;
    font.setPointSize(12);
    //添加：底部状态通知
    customNoteLabel->setFont(font);
    customNoteLabel->setWordWrap(true);
    // 设置文本可被鼠标选中
    customNoteLabel->setTextInteractionFlags(Qt::TextSelectableByMouse);
    // centralLayout->addWidget(noteLabel);
    // textOperateLayout.addWidget(&customNoteLabel);

    // 创建调色板对象
    QPalette palette;
    // 设置前景色为浅褐色
    palette.setColor(QPalette::WindowText, QColor(51, 51, 51));
    // 应用调色板到QLabel
    customNoteLabel->setPalette(palette);
}

void MainWindow::handleTextChanged(){
    if(up_edit->toPlainText()!=""){
        up_copyTextBtn->setEnabled(true);
        if(!up_edit->textCursor().hasSelection()){
            up_copyTextBtn->setText("复制文本");
        }else{
            up_copyTextBtn->setText("复制已选文本");
        }
    }else{
        up_copyTextBtn->setText("复制文本");
        up_copyTextBtn->setEnabled(false);
    }
}
void MainWindow::receiveGraphicsViewSelected(const QImage &selectedImage){
    addOrcTextTask(selectedImage);
}

// 收到粘贴图片事件：
// 1.显示图片
// 2.识别图片（若勾选设置选项）
void MainWindow::onPasteImageClicked(){
    QClipboard *clipboard = QApplication::clipboard();
    QString text = clipboard->text();
    // qDebug()<<"收到粘贴数据:"<<text;
    
    const QMimeData *mimeData = clipboard->mimeData();
    QPixmap pixmap;
    if (mimeData->hasImage()) {
        // if (variant.canConvert<QImage>()) {
        //     QImage image = variant.value<QImage>();
        // }
        pixmap = qvariant_cast<QPixmap>(mimeData->imageData());
        // qDebug()<<"Ctr + V 图片数据大小："<<pixmap.width()<<" x "<<pixmap.height();
		// showNotify(QString("粘贴图像分辨率：%1 x %2").arg(pixmap.width()).arg(pixmap.height()));
    }
    if(text.startsWith("file:///")){
        QString filePath = text.remove("file:///");
        // qDebug()<<"Ctr+V粘贴文件:"<<filePath;
        QFileInfo fileInfo(filePath);
        // 判断文件是否为图片，你可以根据需要使用不同的方法
        QStringList imageExtensions  = {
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
        QString extension = fileInfo.suffix().toLower();
        if(imageExtensions.contains(extension)){
            pixmap = QPixmap(filePath);
        }
    }
    if(!pixmap.isNull()){
       // QString message = QString("粘贴图像分辨率：%1 x %2").arg(pixmap.width()).arg(pixmap.height());
        // qDebug()<<message;
        showNotify(QString("粘贴图像分辨率：%1 x %2").arg(pixmap.width()).arg(pixmap.height()));
        // up_noteLabel->setText(message);
        QImage image = pixmap.toImage();
        // bp_imageView->resetMouseState();
        bp_imageView->receiveImage(image);
        // bp_imageView->updatePixmap(pixmap);
        // 判断粘贴后是否自动识别
        if(ConfigNames::get(ConfigNames::pasteImageAutoOcr,0) == 1){
            addOrcTextTask(image);
            return;
        }
    }else{
        showNotify("未获取到粘贴板图片.",NotifyType::Warning);
        // up_noteLabel->setText("未获取到粘贴板图片.");
    }
}
void MainWindow::onCopyTextClicked(){
    QClipboard *clipboard = QApplication::clipboard();
    if(up_edit->textCursor().selectedText()!=""){
        QString textToCopy = up_edit->textCursor().selectedText();
        clipboard->setText(textToCopy);
        showNotify("选中文本已复制.");
        // up_noteLabel->setText("选中文本已复制.");
    }else if(up_edit->toPlainText()!=""){
        clipboard->setText(up_edit->toPlainText());
        // up_noteLabel->setText("所有文本已复制.");
        showNotify("所有文本已复制.");
    }
    // 设置窗口初始状态为最小化
    if (ConfigNames::get(ConfigNames::copyTextAfterAutoMiniWindow, 0) == 1) {
        this->setWindowState(Qt::WindowMinimized);
    }
}
void MainWindow::handleTextSelectionChanged(){
    if(up_edit->textCursor().hasSelection()){
        up_copyTextBtn->setText("复制已选文本");
    }else{
        up_copyTextBtn->setText("复制文本");
    }
}
void MainWindow::receiveMessageResult(QString content,int code) {
    // qDebug()<<"已收到消息，消息编码："<<code;
    taskCount -= 1;
    if(code==MessageCode::OCR_OK){
        QString result = ocrTextFormat(content);
        if(ConfigNames::get(ConfigNames::ocrTextRemoveBlankLine,0)==1){
            result = removeBlankLines(result);
        }
        QString message = "";
        if(result!=""){
            up_edit->setPlainText(result);
        }else{
            message = "，但未识别出内容.";
        }
        if(taskCount==0){
            up_noteLabel->setText("识别完成"+message);
			showNotify("识别完成" + message,NotifyType::Success);
        }else{
            // up_noteLabel->setText("已识别1个"+message);
            showNotify("已识别1个" + message, NotifyType::Success);
        }


    }else if(code==MessageCode::OCR_ERR){
        showNotify(content, NotifyType::Warning);
        // up_noteLabel->setText(content);
    }
   /* QSplitter* splitter = findChild<QSplitter*>(ConfigNames::windowLayoutType);
    splitter->showNormal();*/
    

}

QString MainWindow::ocrTextFormat(QString content){
    if(content.isEmpty()){
        return content;
    }
    int cnt = 0;
    bool isChinese = false;
    QString result;
    int len = content.length() - 1;
    while(cnt<len){
        if(isChinese && content.at(cnt)==' ' && ((content.at(cnt+1).unicode()>=0x4e00 &&  content.at(cnt+1).unicode()<=0x9fa5) || content.at(cnt+1).isPunct())){
            cnt += 1;
            isChinese = false;
            continue;
        }
        result += content[cnt];
        ushort unicode = content.at(cnt).unicode();
        if (unicode >= 0x4e00 && unicode <= 0x9fa5){
            isChinese = true;
        }else{
            isChinese = false;
        }
        cnt += 1;
    }
    return result;
}

void MainWindow::receiveGraphicsPixmapItemAdded(){
    QString fileName = bp_imageView->property("fileName").toString();
    // up_noteLabel->setText("已加载图片："+fileName);
	showNotify("已加载图片：" + fileName);
    if(ConfigNames::get(ConfigNames::pasteImageAutoOcr,0)==1){
        onPixmapOcrClicked();
    }
}

// void MainWindow::hideEvent(QHideEvent *event){
//     // QMainWindow::hideEvent(event);
//     qDebug()<<"hideEvent...";
// }

void MainWindow::onHelpClicked(){
    // 创建一个QDialog
    QDialog dialog(this);
    dialog.setWindowTitle("帮助");
    // 创建一个QLabel
    QLabel label;
    // 设置固定宽度
    //label.setFixedWidth(300);
    // 启用自动换行
    label.setWordWrap(true);
    // 设置文本可被鼠标选中
    label.setTextInteractionFlags(Qt::TextSelectableByMouse);
    QString content = "快捷键\n\n";
    content += "    图像显示区【Ctrl】+【Shift】+【鼠标滚轮】组合键，滚轮向下旋转->顺时针旋转，滚轮向上旋转->逆时针旋转\n";
    content += "    图像显示区【Ctrl】+【鼠标滚轮】组合键，可实现图片放大缩小\n";
    content += "    图像显示区【Ctrl】+【V】组合键，可实现图片直接粘贴\n";
    content += "    系统快捷键【Ctrl】+【PrtSc】组合键，可实现立即截屏\n";
    content += "    【设置】中可依据个人使用习惯自定义截屏、粘贴图片、复制文本后的操作行为\n";
    label.setText(content);
    // 创建一个垂直布局管理器
    QVBoxLayout layout(&dialog);
    layout.addWidget(&label);
    // 显示对话框
    dialog.exec();
}

void MainWindow::onAboutClicked() {
    if (!up_aboutDialog) {  // 如果窗口不存在才创建
        up_aboutDialog = new QDialog(this);
        up_aboutDialog->setAttribute(Qt::WA_DeleteOnClose); // 关闭自动删除
        up_aboutDialog->setWindowTitle("关于SnapOCR");
        QLabel* label = new QLabel(up_aboutDialog);
        label->setWordWrap(true);
        label->setTextInteractionFlags(Qt::TextSelectableByMouse);

        QString content = QStringLiteral(
            "版本：1.5.0\n\n"
            "介绍：SnapOCR 是由 C++ 开发的光学文本识别工具，可识别中英文字符，支持快捷键截屏、图片文件识别，并允许手动缩放或旋转以改善识别效果\n"
            "识别引擎基于开源 Tesseract OCR (LSTM)，内置中英文训练数据，可准确识别标准中英文字体，对中文斜体字识别度略低；软件完全本地化，无需网络，保护数据安全\n\n"
            "作者：zengw\n\n"
            "版权与许可声明：\n"
            "© 2025–2026 zengw\n"
            "SnapOCR 为原创软件，遵循 MIT License，允许自由使用、复制、修改及分发，包括商业用途\n\n"
            "第三方组件：\n"
            "· Tesseract OCR\n"
            "   用于文字识别，开源引擎由 HP 开发，后由社区与 Google 维护\n"
            "   Copyright © 2006–2023 Google LLC\n"
            "   Licensed under Apache License, Version 2.0\n\n"
            "· Qt 6 (社区版) - LGPL 3.0 / GPL 3.0\n\n"
            "详细信息请参见 LICENSE.txt 文件\n\n"
            "文件信息：\n"
        );
        content += QString("· 配置文件：%1\n  用于保存设置\n")
            .arg(AppPaths::configPath());
        content += QString("· 日志文件：%1\n  用于排查问题\n")
            .arg(AppPaths::logDir());
        label->setText(content);

        QVBoxLayout* layout = new QVBoxLayout(up_aboutDialog);
        layout->addWidget(label);

        // 关闭时指针置空
        connect(up_aboutDialog, &QDialog::destroyed, this, [this]() {
            up_aboutDialog = nullptr;
        });
    }
    up_aboutDialog->raise();          // 提到最前
    up_aboutDialog->activateWindow(); // 激活窗口
    up_aboutDialog->show();           // 非模态显示
}

void MainWindow::onOpenButtonClicked(){
    // 打开文件选择器
    QString filePath = QFileDialog::getOpenFileName(this, "选择图片", "", "图片文件 (*.png *.jpg *.jpeg)");
    if (filePath != "") {
        // 创建一个QPixmap对象，并从选择的文件中加载图片
        QPixmap pixmap(filePath);
        QImage image = pixmap.toImage();
        // bp_imageView->resetMouseState();
        bp_imageView->receiveImage(image);
        // bp_imageView->updatePixmap(pixmap);
        this->setProperty("path",filePath);
        QFileInfo fileInfo(filePath);
        // up_noteLabel->setText("已打开图片："+fileInfo.fileName());
		showNotify("已打开图片：" + fileInfo.fileName());
        // 创建一个QLabel对象，并设置其内容为加载的图片
        //QLabel label;
        //label.setPixmap(pixmap);

        // 调整窗口大小以适应图片大小
        //label.resize(pixmap.width(), pixmap.height());

        // 显示窗口
        //label.show();
    }
}



void MainWindow::onSaveButtonClicked(){
    QImage currImage = bp_imageView->getTransformedImage();
    if(!currImage.isNull()){
        
        bool autoSave = ConfigNames::get(ConfigNames::ocrImageSavedPrefrence, false);
        QString saveDir = ConfigNames::get(ConfigNames::ocrImageSavedDir, QString());
       //  qDebug() << "saveDir=" << saveDir;
       if (saveDir.isEmpty() || !QDir(saveDir).exists()) {
             // 如果目录无效，临时切换到询问模式
           // up_noteLabel->setText("目录无效，请到设置出指定保存目录");
		   showNotify("目录无效，请到【设置】指定保存目录", NotifyType::Warning);
           return;
        }
       QString filePath = "";
        if (autoSave) {
            // 生成文件名并保存
            QString timestamp = QDateTime::currentDateTime().toString("yyyyMMdd_HHmmss");
            filePath = saveDir + "\\ocr_" + timestamp + ".png";
            // QFileInfo(filePath).fileName()
        }
        else {
            // 打开文件选择器
            QString filter =
                "PNG图像 (*.png);;" \
                "JPEG图像 (*.jpg *.jpeg *.jpe *.jfif);;" \
                "BMP位图 (*.bmp);;" \
                "GIF图像 (*.gif);;" \
                "TIFF图像 (*.tiff *.tif);;" \
                "WebP图像 (*.webp);;" \
                "所有文件 (*.*)";
            // QString directory = "D:/临时文件";
            // 设置默认文件名和扩展名
            QString defaultFileName = "未命名图片.png";
            QString defaultFilePath = QDir(saveDir).filePath(defaultFileName);

            filePath = QFileDialog::getSaveFileName(this, "保存为...", defaultFilePath, filter);

        }
        // 打开文件选择器
        if (filePath != "") {
            // 将图片保存到指定的文件路径
            // currImage.save(filePath);
            bool state = bp_imageView->saveWithBestQuality(currImage, filePath);
            QString msg = state ? "图片已保存：" : "图片保存失败：";
            up_noteLabel->setText(msg + filePath);
			showNotify(msg + filePath, state ? NotifyType::Success : NotifyType::Error);
            return;
        }
        else {
            // up_noteLabel->setText("保存无效");
			showNotify("已取消保存", NotifyType::Warning);
        }
    }else{
        // up_noteLabel->setText("没有可保存的图片.");
		showNotify("没有可保存的图片.", NotifyType::Warning);
    }
    
}

void MainWindow::onCopyImageClicked(){
    QImage currImage = bp_imageView->getTransformedImage();
    if(!currImage.isNull()){
        // QImage currImage = pixmap.toImage();
        // 加载图片到QImage对象
        //QImage image("path/to/image.png");
        // 获取系统剪贴板
        QClipboard *clipboard = QApplication::clipboard();
        // 将图片复制到剪贴板
        clipboard->setImage(currImage);
		showNotify("图片已复制到粘贴板.");
        // up_noteLabel->setText("图片已复制到粘贴板.");
    }else{
        // up_noteLabel->setText("没有可复制的图片.");
		showNotify("没有可复制的图片.", NotifyType::Warning);
    }
}

void MainWindow::onCaptureButtonClicked() {
    // 如果已有截屏窗口实例
    if (screenCapture) {
        screenCapture->raise();
        screenCapture->activateWindow();
        return; // 复用已有窗口
    }
    // 隐藏主窗口
    this->setWindowOpacity(0);
    this->hide();

    // 创建 ScreenCapture 实例
    screenCapture = new ScreenCapture(nullptr);
    screenCapture->setAttribute(Qt::WA_DeleteOnClose);

    // 设置信号槽
    connect(screenCapture, &ScreenCapture::signalCaptureFinished,
        this, &MainWindow::receiveScreenCapture);

    connect(screenCapture, &ScreenCapture::signalCaptureCancel,
        this, &MainWindow::receiveCaptureCancel);

    // 窗口关闭时清理指针，并显示主窗口
    connect(screenCapture, &QObject::destroyed, this, [this]() {
        screenCapture = nullptr;
        this->setWindowOpacity(1.0);
        this->show();
        });

    // 配置截屏偏好
    screenCapture->setCapturePreference(
        ConfigNames::get(ConfigNames::captureAutoOcr, 0) == 1
    );
    // 显示截屏窗口
    screenCapture->show();
    screenCapture->raise();
    screenCapture->activateWindow();
}



//监听ctr + v 事件
void MainWindow::keyPressEvent(QKeyEvent *event) {    
    //qDebug()<<"按下键盘："<<event->key();
    if (event->modifiers() == Qt::ControlModifier && event->key() == Qt::Key_O) {
        onOpenButtonClicked();
    }else if (event->modifiers() == Qt::ControlModifier && event->key() == Qt::Key_S) {
        onSaveButtonClicked();
    }else if (event->modifiers() & Qt::ControlModifier && (event->modifiers() & Qt::ShiftModifier) && event->key() == Qt::Key_C) {
        onCopyImageClicked();
    }else if (event->modifiers() == Qt::ControlModifier && event->key() == Qt::Key_V) {
        onPasteImageClicked();
    }else if(event->modifiers() == Qt::ControlModifier && ( event->key() == Qt::Key_Return ||  event->key() ==Qt::Key::Key_Enter)){
        onPixmapOcrClicked();
    }else{
        QMainWindow::keyPressEvent(event);
    }
}

void MainWindow::onPixmapOcrClicked(){
    this->bp_imageView->refreshImageOcr();
}

void MainWindow::addOrcTextTask(const QImage &selectedImage){

    // 锁定图片
    // bp_imageView->setImageMode(1);
    // imageModeAction.setChecked(true);
    if(selectedImage.width()>0 && selectedImage.height()>0){
        // 创建一个任务并将其添加到线程池
        showNotify("正在识别...",NotifyType::Processing);
        taskCount += 1;
        QImage image = bp_imageView->preprocessForOcr(selectedImage);
        Pix *pix = ImageTool::qImageToPix(image);
        OcrTextTask* task = new OcrTextTask(pix);
        task->setAutoDelete(true);
        threadPool.start(task); 
    }
}


void MainWindow::receiveCaptureCancel(){
    this->setWindowOpacity(1);
    this->showNormal();
}
void MainWindow::receiveScreenCapture(const QImage &selectedImage){
    // qDebug()<<"收到截屏图片大小："<<selectedImage.size();
    // showNotify("正在识别");
    // QImage image = caturePixmap.toImage();
    //QImage imageTarget = ImageTool::toGrayBinaryImage(image);
    bp_imageView->receiveImage(selectedImage);
    // bp_imageView->updatePixmap(caturePixmap);
    // bp_imageView->resize(caturePixmap.size() / caturePixmap.devicePixelRatio());

    this->setWindowOpacity(1);
    // 最小化窗口
    // 确保最小化窗口正常显示出来
    this->showNormal();

    up_splitter->widget(0)->show();
    up_splitter->widget(1)->show();
   /* up_splitter->setSizes({
       static_cast<int>(up_splitter->width() * 0.5),
       static_cast<int>(up_splitter->width() * 0.5)
        });*/
    // up_splitter->setSizes({6,4});
    addOrcTextTask(selectedImage);
}
void MainWindow::iconActivated(QSystemTrayIcon::ActivationReason reason)
{
    static QTimer clickTimer;
    static bool doubleClickPending = false;
    switch (reason) {
    case QSystemTrayIcon::Trigger:
        doubleClickPending = true;
        clickTimer.singleShot(QApplication::doubleClickInterval(), [this]() {
            if (doubleClickPending) {
                // qDebug() << "托盘单击事件";
                this->onCaptureButtonClicked();
                doubleClickPending = false;
            }
            });
        break;
    case QSystemTrayIcon::DoubleClick: // 双击
        // qDebug() << "托盘图标双击";
        doubleClickPending = false;  // 阻止单击处理
        // 可以做其他操作
        if (isVisible() && windowState() != Qt::WindowMinimized) {
            // qDebug() << "窗口正常...";
            return;
        }
        // 确保窗口不是最小化
        if (windowState() & Qt::WindowMinimized) {
            setWindowState(Qt::WindowNoState);
        }
        show();
        raise();           // 把窗口提到前面
        activateWindow();  // 激活窗口，让它获取焦点
        setWindowOpacity(1);
        break;
        //case QSystemTrayIcon::MiddleClick:
        //    qDebug() << "托盘图标中键点击";
        //    break;
        //case QSystemTrayIcon::Context: // 右键菜单
        //    qDebug() << "托盘右键菜单";
        //    break;
    default:
        break;
    }
}
void MainWindow::showTrayTip()
{
    QWidget* tip = new QWidget(nullptr, Qt::ToolTip);
    // tip->setStyleSheet("background-color: #333; color: white; border-radius: 5px; padding: 5px;");
    tip->setStyleSheet(R"(
            background-color: rgba(50,50,50,220);
            color: white;
            border-radius: 8px;
            padding: 8px 12px;
            font-size: 10pt;
        )");
    QLabel* label = new QLabel("程序已最小化到托盘", tip);
    QVBoxLayout* layout = new QVBoxLayout(tip);
    layout->addWidget(label);
    tip->setLayout(layout);
    tip->adjustSize();  // 根据内容自动调整大小
    tip->setAttribute(Qt::WA_DeleteOnClose);  // 关键：关闭自动释放内存

    // 获取鼠标所在屏幕
    QScreen* screen = QGuiApplication::screenAt(QCursor::pos());
    if (screen) {
        QRect screenGeom = screen->availableGeometry(); // 可用区域，不含任务栏
        QPoint pos(screenGeom.right() - tip->width() - 10,  // 右下角偏移 10px
            screenGeom.bottom() - tip->height() - 10);
        tip->move(pos);
    }
    else {
        // 兜底，直接在当前鼠标位置
        tip->move(QCursor::pos());
    }
    tip->show();
    // 2秒后自动关闭
    QTimer::singleShot(2000, tip, &QWidget::close);
}

void MainWindow::closeEvent(QCloseEvent* event)
{
    // 如果托盘可用，隐藏窗口而不是退出
    if (trayIcon->isVisible()) {
        hide();
        showTrayTip();
        // trayIcon->showMessage("SnapOCR", "程序已最小化到托盘", QSystemTrayIcon::NoIcon, 2000);
        event->ignore(); // 阻止窗口真正关闭
    }
    else {
        // QMessageBox::information(this, "SnapOCR", "程序已关闭");
        QMainWindow::closeEvent(event);
    }
}
void MainWindow::initLabel(QLabel& label) {
    QFont font;
    //font.setItalic(true);
    font.setPointSize(12);
    QPalette palette = label.palette();
    // 设置前景色为浅黑色（RGB: 86, 86, 86）
    palette.setColor(QPalette::WindowText, QColor(86, 86, 86));
    label.setPalette(palette);
    label.setFont(font);
    label.setWordWrap(true);
}
QString MainWindow::removeBlankLines(const QString& content)
{
    QStringList lines = content.split(QRegularExpression("\r\n|\n|\r"), Qt::KeepEmptyParts);
    QStringList result;
    for (const QString& line : lines) {
        if (!line.trimmed().isEmpty()) {
            result.append(line);
        }
    }
    return result.join('\n');
}
void MainWindow::onWindowLayoutButtonClicked(int id) {
    // tempPreferenceInfo.windowLayoutType = id;
    ConfigNames::set(ConfigNames::windowLayoutType, id);
    // qDebug() << "window layout Button" << id << "clicked";
}

MainWindow::~MainWindow()
{
   // qDebug() << "=== MainWindow 析构开始 ===";

   //首先断开所有信号连接，防止新信号触发
    disconnect();  // 断开所有连接

    // 2. 断开全局信号连接（需要在 disconnect() 之后吗？实际上 disconnect() 已经处理了）
    GlobalSignals* instance = GlobalSignals::instance();
    if (instance) {
        instance->disconnect(this);
    }
    // 3. 阻止事件处理
    blockSignals(true);

    // 4. 等待线程池任务完成（在断开连接后）
    // 设置超时，避免无限等待
    if (!threadPool.waitForDone(2000)) {  // 等待2秒
       //  qWarning() << "线程池等待超时，强制清理";
        threadPool.clear();  // 清理未开始的任务
    }
	// 3. 检查布局状态
    // qDebug() << "检查布局状态:";
    // qDebug() << "centralLayout 父对象:" << lp_centralLayout->parent();
    // qDebug() << "imageTextViewLayout 父对象:" << imageTextViewLayout.parent();
    // qDebug() << "textOperateLayout 父对象:" << up_textOperateLayout->parent();
    // qDebug() << "=== MainWindow 析构结束 ===";
}
