#include "GameType.h"

namespace CALUMI::Motion
{
    QString gameTypeToStr(const GameType type, const char format)
    {
        switch (type)
        {
        case GameType::NONE:
            return "NONE";
        case GameType::SF1:
            {
                if (format == 'l' || format == 'L')
                    return "Starfield";

                return "SF1";
            }
        case GameType::SEN:
            {
                if (format == 'l' || format == 'L')
                    return "Sentinel";

                if (format == 's' || format == 'S')
                    return "Sen";

                if (format == 't' || format == 'T')
                    return "TES6";

                return "SEN";
            }
        default:
            return "UNDEFINED";
        }
    }

    GameType gameTypeFromStr(const QString& str)
    {
        static const QHash<QString, GameType> gameTypeMap = {
            {"sf", GameType::SF1},
            {"sf1", GameType::SF1},
            {"starfield", GameType::SF1},
            {"sen", GameType::SEN},
            {"sentinel", GameType::SEN},
            {"tes6", GameType::SEN},
        };

        return gameTypeMap.value(str.toLower(), GameType::NONE);
    }
}
