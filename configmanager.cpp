#include "configmanager.h"
#include <QJsonDocument>
#include "notification.h"
#include "apppaths.h"
ConfigManager::ConfigManager() {
    loadConfigs();
}

void ConfigManager::loadConfigs(){
    //定义文件对象
    QFile file(AppPaths::configPath());
    // qDebug()<<"访问设置文件："<<AppPaths::configPath();
    //打开文件，读写文件
    if (file.open(QIODevice::ReadWrite | QIODevice::Text)) {
        QTextStream inStream(&file);
        QString jsonContent = inStream.readAll();
        // qDebug()<<"加载设置内容："<<jsonContent;
        if(jsonContent.isNull()){
            return;
        }
        QJsonDocument jsonDoc = QJsonDocument::fromJson(jsonContent.toUtf8());
        //QJsonDocument 转为 QJsonObject
        QJsonObject jsonObj = jsonDoc.object();
        QJsonObject root = jsonDoc.object();
        for (auto it = root.begin(); it != root.end(); ++it) {
            QString key = it.key();
            QJsonObject itemObj = it.value().toObject();
            ConfigItem currItem = ConfigItem::parseConfigItem(itemObj);
            // ConfigItem defaultItem = configs[key];
            ConfigNames::set(key, currItem.value);
            bakedConfigs[key] = currItem;
            // configs[key].value = currItem.value;
        }
        file.close();
    }else{
        qWarning()<<"初始化加载设置数据失败，无法打开文件.";
    }

}

Notification ConfigManager::saveConfigs(){
    QString filePath = AppPaths::configPath();
    QFileInfo fileInfo(filePath);
    QString directoryPath = fileInfo.path();
    QFile file(filePath);
    // qDebug()<<"filePath:"<<filePath;
    // 判断目录是否存在，如果不存在则创建
    QDir directory;
    if (!directory.exists(directoryPath)) {
        if (directory.mkpath(directoryPath)) {
            qInfo() << "成功创建设置文件: " << directoryPath;
        } else {
            qWarning() << "创建设置文件失败: " << directoryPath;
            return {NotifyType::Error, "无法创建配置文件." };
        }
    }
    if (file.open(QIODevice::WriteOnly)) {
        QJsonObject root = mapToJson(ConfigNames::getConfigs());
        QJsonDocument jsonDocument(root);
        QString json = jsonDocument.toJson(QJsonDocument::Indented);
        QTextStream out(&file);
        out << json;
        file.close();
       //  qDebug()<<"设置内容已保存："<<json;
    } else {
        qWarning() << "无法打开配置文件!";
        return  { NotifyType::Error, "无法打开配置文件："+ filePath };
    }
    // 备份作为新的数据
    this->bakedConfigs = ConfigNames::getConfigs();
    return { NotifyType::Success,  "保存成功" };
}

void ConfigManager::recoverBakedConfigs(){
    for (auto it = bakedConfigs.constBegin(); it != bakedConfigs.constEnd(); ++it) {
        const QString &key = it.key();
        const ConfigItem &item = it.value();
         ConfigNames::set(key, item.value);
    }
    // qDebug()<<"已恢复原始数据";

}
