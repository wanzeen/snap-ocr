#pragma once

#include <QWidget>
#include <QDialog>
#include "configmanager.h"

class PreferenceDialog  : public QDialog
{
	Q_OBJECT

signals:
	//图片选中事件： 鼠标选中图像局部区域，通知主窗口、OCR等处理
	void savedPreferenceSettings(const Notification& info);

private:
	ConfigManager configManager;
public:
	PreferenceDialog(QWidget *parent);
	~PreferenceDialog();
	//void savePreferenceSetting();
	void cancelPreferenceSetting();
	void receivePreferenceCheckBoxChanged(bool state);
};

