#include "GraphTreeProxy.h"
#include "INode.h"

namespace CALUMI::Motion
{
    GraphTreeProxy::GraphTreeProxy(QObject* parent) : QAbstractItemModel(parent)
    {

    }

    QHash<int, QByteArray> GraphTreeProxy::roleNames() const
    {
        static QHash<int, QByteArray> output = {
            {static_cast<int>(GraphModel::Role::NodeId), "nodeId"},
            {static_cast<int>(GraphModel::Role::NodeType), "nodeType"},
            {static_cast<int>(GraphModel::Role::NodeTypeStr), "nodeTypeStr"},
            {static_cast<int>(GraphModel::Role::NodeTitle), "nodeTitle"},
            {static_cast<int>(GraphModel::Role::NodeSubtitle), "nodeSubtitle"},
            {static_cast<int>(GraphModel::Role::NodeGroup), "nodeGroup"},
            {static_cast<int>(GraphModel::Role::ChildCount), "childCount"},
            {static_cast<int>(GraphModel::Role::CanHaveChildren), "canHaveChildren"},
            {static_cast<int>(GraphModel::Role::NodePosition), "nodePosition"},
            {static_cast<int>(GraphModel::Role::ExpandedNodePosition), "expandedNodePosition"},
            {static_cast<int>(GraphModel::Role::NodeDiagnosticLevel), "nodeDiagnosticLevel"},
        };

        return output;
    }

    int GraphTreeProxy::rowCount(const QModelIndex& parent) const
    {
        if (!m_model || parent.column() > 0)
            return 0;

        const auto qPtr = static_cast<QObject*>(parent.internalPointer());

        if (!qPtr)
            return 0;

        if (!parent.isValid())
            return static_cast<int>(m_model->childNodeIds({}).count());

        if (const auto nodePtr = qobject_cast<INode*>(qPtr))
        {
            const auto nodeId = nodePtr->nodeId();
            return static_cast<int>(m_model->childNodeIds(nodeId).count());
        }

        return 0;
    }

    int GraphTreeProxy::columnCount([[maybe_unused]] const QModelIndex& parent) const
    {
        return 1;
    }

    QModelIndex GraphTreeProxy::index(const int row, const int column, const QModelIndex& parent) const
    {
        if (!m_model || !hasIndex(row, column, parent))
            return {};

        QUuid nodeId = {};

        if (parent.isValid())
        {
            const auto qPtr = static_cast<QObject*>(parent.internalPointer());
            if (const auto nodePtr = qobject_cast<INode*>(qPtr))
                nodeId = nodePtr->nodeId();
        }

        const auto list = m_model->childNodeIds(nodeId);

        if (row < 0 && row >= list.count())
            return {};

        return createIndex(row, column, m_model->node(list.at(row)));
    }

    QModelIndex GraphTreeProxy::index(const QUuid nodeId) const
    {
        const auto nodePtr = m_model->node(nodeId);
        if (!m_model || !nodePtr)
            return {};

        const auto parentList = m_model->childNodeIds(nodePtr->parentId());
        return createIndex(static_cast<int>(parentList.indexOf(nodeId)), 0, nodePtr);
    }

    QModelIndex GraphTreeProxy::parent(const QModelIndex& child) const
    {
        if (!m_model || !child.isValid())
            return {};

        const auto nodePtr = qobject_cast<INode*>(static_cast<QObject*>(child.internalPointer()));

        if (!nodePtr)
            return {};

        return index(nodePtr->parentId());
    }

    QVariant GraphTreeProxy::data(const QModelIndex& index, const int role) const
    {
        if (!m_model || !index.isValid())
            return {};

        const auto nodePtr = qobject_cast<INode*>(static_cast<QObject*>(index.internalPointer()));

        if (!nodePtr)
            return {};

        switch (role)
        {
        case static_cast<int>(GraphModel::Role::NodeId):
            return nodePtr->nodeId();
        case static_cast<int>(GraphModel::Role::NodeType):
            return nodePtr->type();
        case static_cast<int>(GraphModel::Role::NodeTypeStr):
            return nodePtr->typeName();
        case static_cast<int>(GraphModel::Role::NodeTitle):
            return nodePtr->title();
        case static_cast<int>(GraphModel::Role::NodeSubtitle):
            return nodePtr->subtitle();
        case static_cast<int>(GraphModel::Role::NodeGroup):
            return nodePtr->nodeGroup();
        case static_cast<int>(GraphModel::Role::ChildCount):
            return m_model->childNodeIds(nodePtr->nodeId()).count();
        case static_cast<int>(GraphModel::Role::CanHaveChildren):
            return nodePtr->canHaveChildren();
        case static_cast<int>(GraphModel::Role::NodePosition):
            return nodePtr->position();
        case static_cast<int>(GraphModel::Role::ExpandedNodePosition):
            return nodePtr->expandedPosition();
        default:
            return {};
        }
    }

    bool GraphTreeProxy::setData(const QModelIndex& index, const QVariant& value, const int role)
    {
        if (!m_model || !index.isValid())
            return {};

        const auto nodePtr = qobject_cast<INode*>(static_cast<QObject*>(index.internalPointer()));

        if (!nodePtr)
            return {};

        switch (role)
        {
        case static_cast<int>(GraphModel::Role::NodeGroup):
            {
                if (value.canConvert<QString>())
                    return m_model->setNodeGroup(nodePtr->nodeId(), value.toString());
                break;
            }
        default:
            break;
        }
        return false;
    }

    GraphModel* GraphTreeProxy::sourceModel() const
    {
        return m_model;
    }

    void GraphTreeProxy::resetSourceModel()
    {
        beginResetModel();
        std::ignore = m_model ? m_model->disconnect(this) : false;
        m_model = Q_NULLPTR;
        endResetModel();
        Q_EMIT sourceModelChanged();
    }

    void GraphTreeProxy::setSourceModel(GraphModel* model)
    {
        if (model == m_model)
            return;

        beginResetModel();
        std::ignore = m_model ? m_model->disconnect(this) : false;
        m_model = model;

        if (m_model)
        {
            connect(m_model, &QObject::destroyed, this, &GraphTreeProxy::resetSourceModel);
            connect(m_model, &GraphModel::nodeRowsAboutToBeInserted, this, [this](const QUuid parentNodeId, const int startRow, const int endRow)
            {
                beginInsertRows(index(parentNodeId), startRow, endRow);
            });
            connect(m_model, &GraphModel::nodeRowsInserted, this, [this] { endInsertRows(); });
            connect(m_model, &GraphModel::nodeRowsAboutToBeRemoved, this, [this](const QUuid parentNodeId, const int startRow, const int endRow)
            {
                beginRemoveRows(index(parentNodeId), startRow, endRow);
            });
            connect(m_model, &GraphModel::nodeRowsRemoved, this, [this] { endRemoveRows(); });
            connect(m_model, &GraphModel::nodeRowsAboutToMove, this, [this](const QUuid sourceParentId, const int sourceRowStart,
                                                    const int sourceRowEnd, const QUuid destinationParentId, const int destinationRow)
            {
                const auto srcIdx = index(sourceParentId);
                const auto dstIdx = sourceParentId == destinationParentId ? srcIdx : index(destinationParentId);
                beginMoveRows(srcIdx, sourceRowStart, sourceRowEnd, dstIdx, destinationRow);
            });
            connect(m_model, &GraphModel::nodeRowsMoved, this, [this] { endMoveRows(); });
            connect(m_model, &GraphModel::nodeDataChanged, this, [this](const QUuid nodeId, const QList<int>& roles)
            {
                const auto idx = index(nodeId);

                if (!idx.isValid())
                    return;

                Q_EMIT dataChanged(idx, idx, roles);
            });
        }

        endResetModel();
        Q_EMIT sourceModelChanged();
    }
}
