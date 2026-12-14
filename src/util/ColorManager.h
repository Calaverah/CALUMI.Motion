#pragma once
#include <QQmlEngine>
#include <qloggingcategory.h>
#include <QColor>

namespace CALUMI::Motion
{
    class ColorManager : public QObject
    {
        Q_OBJECT
        QML_ELEMENT
        QML_SINGLETON

        using QObject::QObject;
    public:
        ~ColorManager() override = default;

        static ColorManager& instance();
        static ColorManager* create(const QQmlEngine* qmlEngine, const QJSEngine* jsEngine);

        Q_STATIC_LOGGING_CATEGORY(lcColorMgr, "ColorManager")

        static QColor generateBrightColor();


    };
}
