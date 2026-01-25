#include "apppaths.h"
#include <QStandardPaths>
#include <QDir>

namespace AppPaths {

    QString ensureDir(const QString& path)
    {
        QDir dir(path);
        if (!dir.exists()) {
            dir.mkpath(".");
            qInfo() << "初始化目录:" << dir;
        }
           
        return path;
    }

    QString configDir()
    {
        return ensureDir(
            QStandardPaths::writableLocation(QStandardPaths::AppConfigLocation) + "/config"
        );
    }

    QString dataDir()
    {
        return ensureDir(
            QStandardPaths::writableLocation(QStandardPaths::AppLocalDataLocation)
        );
    }

    QString logDir()
    {
        return ensureDir(
            dataDir() + "/logs"
        );
    }

    QString configPath() {
        return configDir() + "/conf.json";
    }

    
    QString defaultOcrDataDir() {
        return ensureDir(
			QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation) + "/SnapOcrImages"
        );
    }

  
}
