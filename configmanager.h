#ifndef CONFIGMANAGER_H
#define CONFIGMANAGER_H

#include <QString>
#include <QVariant>
#include <QDebug>

#include <QFile>
#include <QFileInfo>
#include <QCoreApplication>
#include <QDir>
#include<QJsonObject>
#include "configitem.h"
#include "notification.h"


struct ConfigNames{

public:
    inline static const QString captureAutoOcr = "captureAutoOcr";
    inline static const QString pasteImageAutoOcr = "pasteImageAutoOcr";
    inline static const QString copyTextAfterAutoMiniWindow = "copyTextAfterAutoMiniWindow";
    inline static const QString enableImageEnhance = "enableImageEnhance";
    // inline static const QString ocrKind="ocrKind";
    inline static const QString windowLayoutType = "windowLayoutType";
    inline static const QString ocrTextRemoveBlankLine = "ocrTextRemoveBlankLine";
    inline static const QString ocrImageSavedDir = "ocrImageSavedDir";
    inline static const QString ocrImageSavedPrefrence = "ocrImageSavedPrefrence";

    // 未知标记
    inline static const QString unknown = "unknown";

    // 安全访问
    inline static ConfigItem getItem(const QString &key) {
        return configs.contains(key) ? configs[key] : ConfigItem(unknown, QVariant());
    }
    template<typename T>
    inline static T get(const QString &key, T defaultValue = T())  {
        // qDebug() << "read key=" << key << ", configs=" << configs[key].toJson();
        if (!configs.contains(key))
            return defaultValue;
        return configs[key].value.value<T>();
    }
    // 受控修改
    inline static void  set(const QString &key, const QVariant &value) {
        if (configs.contains(key))
            configs[key].value = value;
    }
    // 新增：返回当前所有配置项的只读副本
    inline static const QMap<QString, ConfigItem>& getConfigs() {
        return configs;
    }
    inline static const QVariant getAsVariant(const QString &key)  {
        if (!configs.contains(key))
            return QVariant();
        return configs[key].value;
    }
    inline static const QString getTitle(const QString &key){
        if (!configs.contains(key))
            return unknown;
        return  configs[key].title;
    }

private:
    // 内存数据
    inline static QMap<QString, ConfigItem> configs =
        {
            { ConfigNames::captureAutoOcr, ConfigItem("截屏后自动识别", 0) },
            { ConfigNames::pasteImageAutoOcr, ConfigItem("粘贴图像后自动识别", 0) },
            { ConfigNames::copyTextAfterAutoMiniWindow, ConfigItem("复制文本后最小化窗口", 0) },
            { ConfigNames::enableImageEnhance, ConfigItem("启用图像增强", 0) },
            // { ConfigNames::ocrKind, ConfigItem("OCR类型", 2) }, //OCR类型取值：1使用PaddleOCR；2 Tesseract
            { ConfigNames::windowLayoutType, ConfigItem("窗口布局", 1) }, // 窗口布局取值：1使用水平布局；2使用垂直布局
            { ConfigNames::ocrTextRemoveBlankLine, ConfigItem("ocr文本后", 0) },
            { ConfigNames::ocrImageSavedDir, ConfigItem("图片保存目录", "")},
            { ConfigNames::ocrImageSavedPrefrence, ConfigItem("图片保存偏好", 0)}  // 0-每次询问，1-直接保存
    };

};



class ConfigManager
{
public:
    ConfigManager();
    Notification saveConfigs();
    // 恢复备份数据
    void recoverBakedConfigs();


private:
    // 持久化数据，保存时会将 ConfigNames::configs 刷新到 ConfigManager::configs 中并保存到文件
    QMap<QString, ConfigItem> bakedConfigs = ConfigNames::getConfigs();
    void loadConfigs();
    QJsonObject mapToJson(const QMap<QString, ConfigItem> &map)
    {
        QJsonObject root;
        for (auto it = map.constBegin(); it != map.constEnd(); ++it) {
            ConfigItem configItem = it.value();
            root[it.key()] = configItem.toJson();
        }
        return root;
    }

};

#endif // CONFIGMANAGER_H
