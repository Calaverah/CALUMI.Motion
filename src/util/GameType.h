#pragma once
#include <QQmlEngine>

namespace CALUMI::Motion
{
    namespace GameTypeEnum
    {
        Q_NAMESPACE
        QML_ELEMENT

        enum class GameType
        {
            NONE    = 0x0,
            SF1     = 0x1, ///< Starfield
            SEN     = 0x2, ///< TES6 Sentinel
        };

        Q_ENUM_NS(GameType)
        Q_DECLARE_FLAGS(GameTypes, GameType)
        Q_FLAG_NS(GameTypes)
    }

    using GameType = GameTypeEnum::GameType;
    using GameTypes = GameTypeEnum::GameTypes;

    [[nodiscard]] QString gameTypeToStr(GameType type, char format = '\0');
    [[nodiscard]] GameType gameTypeFromStr(const QString& str);
}

Q_DECLARE_OPERATORS_FOR_FLAGS(CALUMI::Motion::GameTypeEnum::GameTypes)
