#pragma once
#include <QQmlEngine>
#include <qtmetamacros.h>


namespace CALUMI::Motion
{
    class NodeEnumClass
    {
        Q_GADGET
        QML_UNCREATABLE("Cannot create enum parent class")
    public:
        enum NodeType : quint32
        {
            UNDEFINED       = 0x0000,
            DEBUG           = 0x0001,
            FO3             = 0x400,
            FNV             = 0x800,
            SSE             = 0xC00,
            FO4             = 0x1000,
            FO76            = 0x1400,
            SF1             = 0x1800,
            SEN             = 0x1C00,
            ENDALL          = 0x2000,

            F03End = FNV - 1,
            FNVEnd = SSE - 1,
            SSEEnd = FO4 - 1,
            FO4End = FO76- 1,
            FO76End= SF1 - 1,
            SF1End = SEN - 1,
            SENEnd = ENDALL - 1,
        };

        Q_ENUM(NodeType)
    };

    using NodeType = NodeEnumClass::NodeType;
}
