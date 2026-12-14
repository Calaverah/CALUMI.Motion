#pragma once
#include <QUuid>
#include <QJsonObject>

#include "PortList.h"

namespace CALUMI::Motion
{
    struct NodeConnection
    {
        QUuid fromNodeId = {};
        QUuid toNodeId = {};
        PortId fromPortId = InvalidPortId;
        PortId toPortId = InvalidPortId;

        void invert();

        [[nodiscard]] QUuid nodeId(PortType portType) const;
        [[nodiscard]] PortId portId(PortType portType) const;
        [[nodiscard]] bool completed() const;

        static NodeConnection fromJson(const QJsonObject& data);

        bool operator==(const NodeConnection&) const = default;
        bool operator!=(const NodeConnection& connection) const { return !(*this == connection); }
    };

    // ReSharper disable once CppParameterMayBeConst
    inline size_t qHash(const NodeConnection& connection, size_t seed = 0) noexcept
    {
        return qHashMulti(seed, connection.fromNodeId, connection.toNodeId, connection.fromPortId, connection.toPortId);
    }

    inline void NodeConnection::invert()
    {
        qSwap(fromNodeId, toNodeId);
        qSwap(fromPortId, toPortId);
    }

    inline QUuid NodeConnection::nodeId(const PortType portType) const
    {
        switch (portType)
        {
            case PortType::IN:
                return toNodeId;
            case PortType::OUT:
                return fromNodeId;
            default:
                return {};
        }
    }

    inline PortId NodeConnection::portId(const PortType portType) const
    {
        switch (portType)
        {
            case PortType::IN:
                return toPortId;
            case PortType::OUT:
                return fromPortId;
            default:
                return InvalidPortId;
        }
    }

    inline bool NodeConnection::completed() const
    {
        return fromNodeId   != QUuid{}
            && toNodeId     != QUuid{}
            && fromPortId   != InvalidPortId
            && toPortId     != InvalidPortId;
    }


    inline PortType oppositePortType(const PortType portType)
    {
        switch (portType)
        {
            case PortType::IN:
                return PortType::OUT;
            case PortType::OUT:
                return PortType::IN;
            case PortType::BOTH:
                return PortType::NONE;
            case PortType::NONE:
                return PortType::BOTH;
            default:
                return PortType::NONE;
        }
    }

    inline bool portTypeIsSingular(const PortType portType)
    {
        return portType == PortType::IN || portType == PortType::OUT;
    }

    inline NodeConnection createIncompleteConnection(const QUuid& nodeId, const PortId portId, const PortType portType)
    {
        switch (portType)
        {
            case PortType::IN:
                return {.fromNodeId = {}, .toNodeId = nodeId, .fromPortId = InvalidPortId, .toPortId = portId};
            case PortType::OUT:
                return {.fromNodeId = nodeId, .toNodeId = {}, .fromPortId = portId, .toPortId = InvalidPortId};
            default:
                return {};
        }
    }

    inline NodeConnection createIncomleteConnection(NodeConnection connection, const PortType portType)
    {
        switch (portType)
        {
            case PortType::IN:
                {
                    connection.fromNodeId = QUuid{};
                    connection.fromPortId = InvalidPortId;
                    break;
                }
            case PortType::OUT:
                {
                    connection.toNodeId = QUuid{};
                    connection.toPortId = InvalidPortId;
                    break;
                }
            case PortType::NONE:
                {
                    connection = NodeConnection{};
                }
            default:
                break;
        }
        return connection;
    }

    inline NodeConnection completeConnection(NodeConnection connection, const QUuid& nodeId, const PortId portId)
    {
        if (connection.completed())
            return connection;

        if (connection.fromNodeId == QUuid{})
        {
            connection.fromNodeId = nodeId;
            connection.fromPortId = portId;
        }
        else
        {
            connection.toNodeId = nodeId;
            connection.toPortId = portId;
        }
        return connection;
    }

    inline QDebug& operator<<(QDebug& ostr, const NodeConnection& connectionId)
    {
        ostr << "(" << connectionId.fromNodeId << ", "
        << (connectionId.fromPortId != InvalidPortId ? QString("%1").arg(connectionId.fromPortId) : "INVALID")
        << ", " << connectionId.toNodeId << ", "
        << (connectionId.toPortId != InvalidPortId ? QString("%1").arg(connectionId.toPortId) : "INVALID")
        << ")";

        return ostr;
    }

    inline NodeConnection NodeConnection::fromJson(const QJsonObject& data)
    {
        return {
            .fromNodeId = QUuid::fromString(data["fromNodeId"].toString()),
            .toNodeId = QUuid::fromString(data["toNodeId"].toString()),
            .fromPortId = static_cast<PortId>(data["fromPortId"].toInteger(InvalidPortId)),
            .toPortId = static_cast<PortId>(data["toPortId"].toInteger(InvalidPortId))
        };
    }
}
