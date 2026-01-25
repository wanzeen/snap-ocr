#ifndef CONFIGITEM_H
#define CONFIGITEM_H
#include <QString>
#include <QVariant>
#include <QDebug>
#include <QJsonObject>
enum class ConfigType {
    Int,
    Bool,
    String,
    Double,
    Unknown
};

struct ConfigItem {
    QString title;
    QVariant value;
    ConfigType type;
    ConfigItem() = default;
    ConfigItem(const QString &title, const QVariant &value): title(title),value(value),type(detectType(value)) {}
    // QString toString() const {
    //     return QString("{title: %1, value: %2}").arg(title).arg(value.toString());
    // }
    bool isValid() const {
        return type != ConfigType::Unknown;
    }


    // 对于 QVariant v = QVariant(); 判断v.typeId()其实为  QMetaType::UnknownType
    static ConfigType detectType(const QVariant &v) {
        switch (v.typeId()) {
        case QMetaType::Int:    return ConfigType::Int;
        case QMetaType::Bool:   return ConfigType::Bool;
        case QMetaType::QString:return ConfigType::String;
        case QMetaType::Double: return ConfigType::Double;
        default:                return ConfigType::Unknown;
        }
    }
    static ConfigType parseType(const QString &typeStr) {
        if (typeStr == "int")    return ConfigType::Int;
        if (typeStr == "bool")   return ConfigType::Bool;
        if (typeStr == "string") return ConfigType::String;
        if (typeStr == "double") return ConfigType::Double;
        return ConfigType::Unknown;
    }


    static ConfigItem parseConfigItem(const QJsonObject &obj) {
        ConfigItem item;
        item.title = obj.value("title").toString();
        item.type  = parseType(obj.value("type").toString());
        QJsonValue v = obj.value("value");
        switch (item.type) {
        case ConfigType::Int:
            item.value = v.toInt();
            break;
        case ConfigType::Bool:
            item.value = v.toBool();
            break;
        case ConfigType::String:
            item.value = v.toString();
            break;
        case ConfigType::Double:
            item.value = v.toDouble();
            break;
        default:
            item.value = QVariant();
            break;
        }

        return item;
    }
    static QString typeToString(ConfigType type) {
        switch (type) {
        case ConfigType::Int:    return "int";
        case ConfigType::Bool:   return "bool";
        case ConfigType::String: return "string";
        case ConfigType::Double: return "double";
        default: return "unknown";
        }
    }
    QJsonObject toJson() const {
        return {
            {"title", title},
            {"value", QJsonValue::fromVariant(value)},
            { "type", typeToString(type)}
        };
    }

};

// 支持 qDebug 输出
inline QDebug operator<<(QDebug dbg, const ConfigItem &item)
{
    dbg.nospace() << "{title:" << item.title << ", value:" << item.value <<",type="<<ConfigItem::typeToString(item.type)<<"}";
    return dbg.space();
}

#endif // CONFIGITEM_H
