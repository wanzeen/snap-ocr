#include "preferencedialog.h"
#include <QLabel>
#include <QMessageBox>
#include <QRadioButton>
#include <QHBoxLayout>
#include <QCheckBox>
#include <QButtonGroup>
#include <QLineEdit>
#include <QPushButton>
#include <QtCore/QStandardPaths>
#include "apppaths.h"
#include <QFileDialog>

PreferenceDialog::PreferenceDialog(QWidget* parent)
    : QDialog(parent)
{
    // 非模态推荐
    setModal(false);

    // 或者明确
    // setWindowModality(Qt::NonModal);

    // QDialog dialog(this);

    this->setWindowTitle("设置");

    QVBoxLayout *dialogLayout = new QVBoxLayout(this);

    QFontMetrics fontMetrics(this->font());
    QSize size = fontMetrics.size(Qt::TextSingleLine, "中");
    int lableWidth = size.width() * 10;


    // // 创建按钮组
    // QButtonGroup buttonGroup;
    // QHBoxLayout octKindLayout;

    // // 选项

    // QLabel ocrKindLabel(ConfigNames::getTitle(ConfigNames::ocrKind));
    // ocrKindLabel.setMinimumWidth(lableWidth);
    // // 创建按钮
    // QRadioButton tesseractBtn("TesseractOCR(默认)");
    // QRadioButton paddleBtn("PaddleOCR");
    // paddleBtn.setProperty("id",ConfigNames::ocrKind);
    // // 添加按钮到按钮组
    // buttonGroup.addButton(&tesseractBtn,1);
    // buttonGroup.addButton(&paddleBtn,2);
    // if(ConfigNames::get(ConfigNames::ocrKind,1)==1){
    //      tesseractBtn.setChecked(true);
    // }else{
    //     paddleBtn.setChecked(true);
    // }
    // // 设置按钮组的排他性
    // buttonGroup.setExclusive(true);
    // octKindLayout.addWidget(&ocrKindLabel);
    // octKindLayout.addWidget(&tesseractBtn);
    // octKindLayout.addWidget(&paddleBtn);
    // QString ocrNote = "注：PaddleOCR 大多数场景下识别效果好，但在标准字体识别也会出现缺漏；TesseractOCR 对英文识别效果好，速度快，但对中文小号斜体字识别有限.";
    // QLabel kindNote(ocrNote);
    // initLabel(kindNote);
    // dialogLayout.addLayout(&octKindLayout);
    // dialogLayout.addWidget(&kindNote);

    QHBoxLayout* captureAfterLayout = new QHBoxLayout();
    // 创建一个QLabel
    QLabel *captureSettingLabel = new QLabel(ConfigNames::getTitle(ConfigNames::captureAutoOcr), this);
    captureSettingLabel->setAlignment(Qt::AlignLeft);
    captureSettingLabel->setMinimumWidth(lableWidth);
    QCheckBox *autoOcrCheck = new QCheckBox("立即识别",this);
    // autoOcrCheck.setProperty("id",1);
    autoOcrCheck->setProperty("id", ConfigNames::captureAutoOcr);
    captureAfterLayout->addWidget(captureSettingLabel);
    captureAfterLayout->addWidget(autoOcrCheck);
    dialogLayout->addLayout(captureAfterLayout);
    autoOcrCheck->setChecked(ConfigNames::get(ConfigNames::captureAutoOcr, 0) == 1);


    QHBoxLayout *pasteImageLayout = new QHBoxLayout();
    QLabel *pasteImageLabel = new QLabel(ConfigNames::getTitle(ConfigNames::pasteImageAutoOcr),this);
    pasteImageLabel->setAlignment(Qt::AlignLeft);
    pasteImageLabel->setMinimumWidth(lableWidth);
    QCheckBox *autoOcrImageCheck = new QCheckBox("立即识别",this);
    // autoOcrImageCheck.setProperty("id",2);
    autoOcrImageCheck->setProperty("id", ConfigNames::pasteImageAutoOcr);
    pasteImageLayout->addWidget(pasteImageLabel);
    pasteImageLayout->addWidget(autoOcrImageCheck);
    dialogLayout->addLayout(pasteImageLayout);
    autoOcrImageCheck->setChecked(ConfigNames::get(ConfigNames::pasteImageAutoOcr, 0) == 1);

    QHBoxLayout* removeBlankLineLayout = new QHBoxLayout();
    QLabel *removeBlankLineLabel = new QLabel(ConfigNames::getTitle(ConfigNames::ocrTextRemoveBlankLine),this);
    removeBlankLineLabel->setAlignment(Qt::AlignLeft);
    removeBlankLineLabel->setMinimumWidth(lableWidth);
    QCheckBox *removeBlankLineCheck = new QCheckBox("移除空白行");
    removeBlankLineCheck->setProperty("id", ConfigNames::ocrTextRemoveBlankLine);
    removeBlankLineLayout->addWidget(removeBlankLineLabel);
    removeBlankLineLayout->addWidget(removeBlankLineCheck);
    dialogLayout->addLayout(removeBlankLineLayout);
    removeBlankLineCheck->setChecked(ConfigNames::get(ConfigNames::ocrTextRemoveBlankLine, 0) == 1);


    // 窗口布局风格
    QHBoxLayout *windowLayout = new QHBoxLayout();
    QLabel *windowLayoutLabel = new QLabel(ConfigNames::getTitle(ConfigNames::windowLayoutType),this);
    windowLayoutLabel->setMinimumWidth(lableWidth);
    // 创建按钮
    QRadioButton *horizationModeBtn = new QRadioButton("水平(默认)",this);
    QRadioButton *verticalModeBtn = new QRadioButton("垂直",this);
    // 创建按钮组
    QButtonGroup *windowLayoutGroup = new QButtonGroup(this);
    // 添加按钮到按钮组
    windowLayoutGroup->addButton(horizationModeBtn, 1);
    windowLayoutGroup->addButton(verticalModeBtn, 2);
    if (ConfigNames::get(ConfigNames::windowLayoutType, 1) == 1) {
        horizationModeBtn->setChecked(true);
    }
    else {
        verticalModeBtn->setChecked(true);
    }
    // 设置按钮组的排他性
    windowLayoutGroup->setExclusive(true);
    windowLayout->addWidget(windowLayoutLabel);
    windowLayout->addWidget(horizationModeBtn);
    windowLayout->addWidget(verticalModeBtn);
    dialogLayout->addLayout(windowLayout);


    QHBoxLayout *coptTextLayout = new QHBoxLayout();
    QLabel *copyTextLabel = new QLabel(ConfigNames::getTitle(ConfigNames::copyTextAfterAutoMiniWindow),this);
    copyTextLabel->setAlignment(Qt::AlignLeft);
    copyTextLabel->setMinimumWidth(lableWidth);
    QCheckBox *autoMiniWindowCheck = new QCheckBox("最小化窗口",this);
    autoMiniWindowCheck->setProperty("id", ConfigNames::copyTextAfterAutoMiniWindow);
    coptTextLayout->addWidget(copyTextLabel);
    coptTextLayout->addWidget(autoMiniWindowCheck);
    autoMiniWindowCheck->setChecked(ConfigNames::get(ConfigNames::copyTextAfterAutoMiniWindow, 0) == 1);
    dialogLayout->addLayout(coptTextLayout);

    //// 保存偏好
    QLabel *ocrSavedPreferLab = new QLabel(ConfigNames::getTitle(ConfigNames::ocrImageSavedPrefrence),this);
    ocrSavedPreferLab->setMinimumWidth(lableWidth);
    QRadioButton *saveImageAskBtn = new QRadioButton("每次询问",this);
    QRadioButton *saveDirectBtn = new QRadioButton("直接保存",this);
	QButtonGroup* ocrSavedPreferGroup = new QButtonGroup(this);
    QHBoxLayout *ocrSavedPreferLayout = new QHBoxLayout();
    // 添加按钮到按钮组
    ocrSavedPreferGroup->addButton(saveImageAskBtn, 0);
    ocrSavedPreferGroup->addButton(saveDirectBtn, 1);
    if (ConfigNames::get(ConfigNames::ocrImageSavedPrefrence, 0) == 1) {
        saveDirectBtn->setChecked(true);
    }
    else {
        saveImageAskBtn->setChecked(true);
    }
    // 设置按钮组的排他性
    ocrSavedPreferGroup->setExclusive(true);
    ocrSavedPreferLayout->addWidget(ocrSavedPreferLab);
    ocrSavedPreferLayout->addWidget(saveImageAskBtn);
    ocrSavedPreferLayout->addWidget(saveDirectBtn);
    dialogLayout->addLayout(ocrSavedPreferLayout);

    //dialogLayout.addWidget(&kindNote);

   // 使用目录
   // QString savePath = saveDirEdit->text();

   // QHBoxLayout enhanceImageLayout;
   // QLabel enhanceImageLabel(ConfigNames::getTitle(ConfigNames::enableImageEnhance) );
   // enhanceImageLabel.setAlignment(Qt::AlignLeft);
   // enhanceImageLabel.setMinimumWidth(lableWidth);
   // QCheckBox enchanceImageCheck("启用");
   // enchanceImageCheck.setProperty("id",ConfigNames::enableImageEnhance);
   // enhanceImageLayout.addWidget(&enhanceImageLabel);
   // enhanceImageLayout.addWidget(&enchanceImageCheck);
   // enchanceImageCheck.setChecked(ConfigNames::get(ConfigNames::enableImageEnhance,1)==1);
   // dialogLayout.addLayout(&enhanceImageLayout);
   // QLabel enchanceDescription("注：提升图片中包含5号及以上较小字体识别准确率，但会使OCR速度降低");
   // QFont font;
   // //font.setItalic(true);
   // font.setPointSize(12);
   // QPalette palette = enchanceDescription.palette();
   // // 设置前景色为浅黑色（RGB: 86, 86, 86）
   // palette.setColor(QPalette::WindowText, QColor(86, 86, 86));
   // enchanceDescription.setPalette(palette);
   // enchanceDescription.setFont(font);
   // dialogLayout.addWidget(&enchanceDescription);

    //// 图片保存目录
    QLabel* ocrImageSavedDirLabel = new QLabel(ConfigNames::getTitle(ConfigNames::ocrImageSavedDir));
    QLineEdit* saveDirEdit = new QLineEdit();
    QPushButton* browseBtn = new QPushButton("浏览...");
    QHBoxLayout* dirLayout = new QHBoxLayout();
    dirLayout->addWidget(ocrImageSavedDirLabel);
    dirLayout->addWidget(saveDirEdit);
    dirLayout->addWidget(browseBtn);
    dialogLayout->addLayout(dirLayout);

    QString defaultImageBaseDir = QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation);
    QString ocrSavedDir = ConfigNames::get(ConfigNames::ocrImageSavedDir, QString());
    saveDirEdit->setText(ocrSavedDir);
    if (ocrSavedDir.isEmpty()) {
        // QString ocrImageDirName = "SnapOcrImages";
        QString defaultOcrImageDir = AppPaths::defaultOcrDataDir();
        // QDir dir(defaultImageBaseDir);
        // if (!dir.exists(ocrImageDirName)) {
        //     dir.mkdir(ocrImageDirName);   // ⚠️ 只能创建一级
        // }
        saveDirEdit->setText(defaultOcrImageDir);
        ConfigNames::set(ConfigNames::ocrImageSavedDir, defaultOcrImageDir);
        configManager.saveConfigs();
        qInfo() << "默认OCR图片保存目录:" << defaultOcrImageDir;
        // showNotify("默认创建OCR图片保存目录:" + defaultOcrImageDir, NotifyType::Success);
    }
    else {
        QDir dir;
        if (!dir.exists(ocrSavedDir)) {
            dir.mkpath(ocrSavedDir);   // 递归创建目录
            // showNotify("OCR图片已保存:" + ocrSavedDir, NotifyType::Success);
            qInfo() << "创建OCR图片保存目录:" << ocrSavedDir;
        }
    }
    // 浏览功能
    connect(browseBtn, &QPushButton::clicked, [saveDirEdit]() {
        QString dir = QFileDialog::getExistingDirectory(nullptr, "选择保存目录", saveDirEdit->text());
        if (!dir.isEmpty()) saveDirEdit->setText(dir);
        });


    // 对话框操作按钮
    QHBoxLayout *operateLayout = new QHBoxLayout();
    QPushButton *savePreferenceBtn = new QPushButton("保存",this);
    QPushButton *cancelPreferenceBtn = new QPushButton("取消",this);
    operateLayout->addWidget(savePreferenceBtn);
    operateLayout->addWidget(cancelPreferenceBtn);
    dialogLayout->addLayout(operateLayout);

    // 添加所有
    // dialog.setLayout(&dialogLayout);
    this->setLayout(dialogLayout);

    // 信号槽连接(勾选)
    connect(autoOcrCheck, &QCheckBox::toggled, this, &PreferenceDialog::receivePreferenceCheckBoxChanged);
    connect(autoOcrImageCheck, &QCheckBox::toggled, this, &PreferenceDialog::receivePreferenceCheckBoxChanged);
    connect(autoMiniWindowCheck, &QCheckBox::toggled, this, &PreferenceDialog::receivePreferenceCheckBoxChanged);
    connect(removeBlankLineCheck, &QCheckBox::toggled, this, &PreferenceDialog::receivePreferenceCheckBoxChanged);

    // 按钮组
    // connect(&buttonGroup, &QButtonGroup::idClicked, this, &MainWindow::onButtonClicked);
    connect(windowLayoutGroup, &QButtonGroup::idClicked, this, [=](int id) {
        ConfigNames::set(ConfigNames::windowLayoutType, id);
     });

    // 信号槽连接
    //connect(savePreferenceBtn, &QPushButton::clicked, this, &QDialog::close);
    connect(cancelPreferenceBtn, &QPushButton::clicked, this, &PreferenceDialog::cancelPreferenceSetting);
    //
    connect(savePreferenceBtn, &QPushButton::clicked, this, [=]() {
        QString savePath = saveDirEdit->text();
        ConfigNames::set(ConfigNames::ocrImageSavedDir, savePath);
        if (auto* checkedBtn = ocrSavedPreferGroup->checkedButton()) {
            ConfigNames::set(
                ConfigNames::ocrImageSavedPrefrence,
                ocrSavedPreferGroup->id(checkedBtn)
            );
        }
        Notification info = configManager.saveConfigs();
        emit savedPreferenceSettings(info);
        close();
    });


 // if (result == QDialog::Accepted) {
 //     QString savePath = saveDirEdit->text();
 //     qDebug() << "保存配置到：" << savePath;
 //     ConfigNames::set(ConfigNames::ocrImageSavedDir, savePath);
 //     // 获取当前选中的按钮
 //     QAbstractButton* checkedBtn = ocrSavedPreferGroup->checkedButton();
 //     if (checkedBtn) {
 //         // qDebug() << "选中的按钮:" << checkedBtn->text();
 //         // 获取按钮的ID
 //         int id = ocrSavedPreferGroup->id(checkedBtn);
 //         // qDebug() << "按钮ID:" << id;
 //         ConfigNames::set(ConfigNames::ocrImageSavedPrefrence, id);
 //     }
 //     // 用户点击了确认按钮
 //     // 执行保存操作
 //     // qDebug()<<"保存设置.";
 //     // preferenceInfo.captureAutoOcr = tempPreferenceInfo.captureAutoOcr;
 //     // preferenceInfo.pasteImageAutoOcr = tempPreferenceInfo.pasteImageAutoOcr;
 //     // preferenceInfo.copyTextAfterAutoMiniWindow = tempPreferenceInfo.copyTextAfterAutoMiniWindow;
 //     // preferenceInfo.enableImageEnhance = tempPreferenceInfo.enableImageEnhance;
 //     // preferenceInfo.ocrKind = tempPreferenceInfo.ocrKind;
 //     // preferenceInfo.windowLayoutType = tempPreferenceInfo.windowLayoutType;
 //     savePreferenceSetting();
 // }
    //else if (result == QDialog::Rejected) {
    //    // 用户点击了取消按钮
    //    // 执行取消操作
    //    qDebug() << "取消设置.";
    //    configManager.recoverBakedConfigs();
    //}
}


//void PreferenceDialog::savePreferenceSetting() {
//    QString savePath = saveDirEdit->text();
//    qDebug() << "保存配置到：" << savePath;
//    ConfigNames::set(ConfigNames::ocrImageSavedDir, savePath);
//    // 获取当前选中的按钮
//    QAbstractButton* checkedBtn = ocrSavedPreferGroup->checkedButton();
//    if (checkedBtn) {
//        // qDebug() << "选中的按钮:" << checkedBtn->text();
//        // 获取按钮的ID
//        int id = ocrSavedPreferGroup->id(checkedBtn);
//        // qDebug() << "按钮ID:" << id;
//        ConfigNames::set(ConfigNames::ocrImageSavedPrefrence, id);
//    }
//
//    configManager.saveConfigs();
//    close();
//    
//    // refreshSettingConfigContext();
//    //Notification info = configManager.saveConfigs();
//    //showNotify(info.message, info.type);
//}

void PreferenceDialog::cancelPreferenceSetting() {
    configManager.recoverBakedConfigs();
    close();
}


void PreferenceDialog::receivePreferenceCheckBoxChanged(bool state) {
    // 获取发送信号的复选框对象
    QCheckBox* senderCheckBox = qobject_cast<QCheckBox*>(sender());
    QString name = senderCheckBox->property("id").toString();
    ConfigNames::set(name, state ? 1 : 0);
    // qDebug()<<"check box name="<<name<<",state="<<state;
}

PreferenceDialog::~PreferenceDialog() = default;