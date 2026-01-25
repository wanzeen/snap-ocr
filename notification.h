// Notification.h
#pragma once

#include <QString>
// 定义类型分类
enum class NotifyType {
    Normal = 0,      // 普通通知
    Success = 1,     // 成功通知
    Error = 2,       // 错误通知
    Warning = 3,     // 警告通知
    Processing = 4   // 处理中通知
};


// 通知消息体（最简单的结构体）
struct Notification {
    NotifyType type;    // 通知类型
    QString message;      // 内容

    // 构造函数
    Notification() : type(NotifyType::Normal) {}
    Notification(NotifyType t, const QString& c) : type(t), message(c) {}
};