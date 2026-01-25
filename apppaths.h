#pragma once


#include <QString>

namespace AppPaths {

	// 配置目录（Roaming）
	QString configDir();

	// 本地数据目录（Local）
	QString dataDir();

	// 日志目录
	QString logDir();

	// 确保目录存在（内部工具）
	QString ensureDir(const QString& path);

	// 配置文件路径
	QString configPath();

	QString defaultOcrDataDir();

}
