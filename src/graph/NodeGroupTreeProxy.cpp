#include "NodeGroupTreeProxy.h"

namespace CALUMI::Motion
{
    bool NodeGroupListProxy::isGroupIndex(const QModelIndex& idx)
    {
        return idx.isValid() && idx.internalId() == InternalGroupId;
    }

    int NodeGroupListProxy::groupRowForChild(const QModelIndex& child)
    {
        return static_cast<int>(child.internalId()) - 1;
    }

    QHash<int, QByteArray> NodeGroupListProxy::roleNames() const
    {
        static QHash<int, QByteArray> output = {
            {static_cast<int>(Role::GroupTitle), "groupTitle"},
            {static_cast<int>(Role::GroupColor), "groupColor"},
            {static_cast<int>(Role::IsGroup), "isGroup"},
            {static_cast<int>(Role::NodeId), "nodeId"},
        };
        return output;
    }

    int NodeGroupListProxy::rowCount(const QModelIndex& parent) const
    {
        if (!m_model || parent.column() > 0)
            return 0;

        if (!parent.isValid())
            return static_cast<int>(m_model->nodeGroups({}).count());

        if (isGroupIndex(parent))
        {
            const int catRow = parent.row();
            const auto list = m_model->nodeGroups(m_targetNodeId);

            if (catRow < 0 || catRow >= list.count())
                return 0;

            return static_cast<int>(list.at(catRow).nodeIds.count());
        }

        return 0;
    }

    int NodeGroupListProxy::columnCount([[maybe_unused]] const QModelIndex& parent) const
    {
        return 1;
    }

    QModelIndex NodeGroupListProxy::parent(const QModelIndex& child) const
    {
        if (!child.isValid() || isGroupIndex(child))
            return {};

        const int catRow = groupRowForChild(child);

        if (catRow < 0 || catRow >= m_model->nodeGroups(m_targetNodeId).count())
            return {};

        return createIndex(catRow, 0, InternalGroupId);
    }

    QModelIndex NodeGroupListProxy::index(const int row, const int column, const QModelIndex& parent) const
    {
        if (column != 0 || row < 0)
            return {};


        const auto list = m_model->nodeGroups(m_targetNodeId);

        if (!parent.isValid())
        {
            if (row >= list.count())
                return {};

            return createIndex(row, column, InternalGroupId);
        }

        if (isGroupIndex(parent))
        {
            const int catRow = parent.row();

            if (catRow < 0 || catRow >= list.size())
                return {};

            if (row >= list.at(catRow).nodeIds.size())
                return {};

            const auto childInternalId = static_cast<quintptr>(catRow) + 1;
            return createIndex(row, column, childInternalId);
        }

        return {};
    }

    QVariant NodeGroupListProxy::data(const QModelIndex& index, const int role) const
    {
        if (!index.isValid())
            return {};

        const auto groupList = m_model->nodeGroups(m_targetNodeId);
        if (isGroupIndex(index))
        {
            if (index.row() < 0 || index.row() >= groupList.count())
                return {};

            const auto& group = groupList.at(index.row());
            switch (role)
            {
            case static_cast<int>(Role::GroupTitle):
                return group.groupName;
            case static_cast<int>(Role::GroupColor):
                return group.groupColor;
            case static_cast<int>(Role::IsGroup):
                return true;
            default:
                return {};
            }
        }

        const auto groupRow = groupRowForChild(index);

        if (groupRow < 0 || groupRow >= groupList.count())
            return {};

        const auto& [groupName, groupColor, nodeIdList] = groupList.at(groupRow);

        switch (role)
        {
        case Qt::DisplayRole:
        case static_cast<int>(Role::NodeId):
            return nodeIdList.at(groupRow);
        case static_cast<int>(Role::IsGroup):
            return false;
        default:
            break;
        }
        return {};
    }

    bool NodeGroupListProxy::setData(const QModelIndex& index, const QVariant& value, const int role)
    {
        if (!m_model || !isGroupIndex(index))
            return false;

        const auto groupList = m_model->nodeGroups(m_targetNodeId);

        if (index.row() < 0 || index.row() >= groupList.count())
            return false;

        const auto& groupData = groupList.at(index.row());
        switch (role)
        {
        case static_cast<int>(Role::GroupTitle):
            {
                if (value.canConvert<QString>())
                    return m_model->renameNodeGroup(groupData.groupName, value.toString(), m_targetNodeId);
                break;
            }
        case static_cast<int>(Role::GroupColor):
            {
                if (value.canConvert<QColor>())
                    return m_model->setNodeGroupColor(groupData.groupName, value.value<QColor>(), m_targetNodeId);
                break;
            }
        default:
            break;
        }

        return false;
    }

    void NodeGroupListProxy::setSourceModel(GraphModel* model)
    {
        if (model == m_model)
            return;

        beginResetModel();
        std::ignore = m_model ? m_model->disconnect(this) : false;
        m_model = model;

        if (m_model)
        {
            connect(m_model, &QObject::destroyed, this, &NodeGroupListProxy::resetSourceModel);
            connect(m_model, &GraphModel::nodeGroupsAboutToBeInserted, this, [this](const QUuid nodeId, const int startRow, const int endRow)
            {
                if (nodeId != m_targetNodeId)
                    return;

                beginInsertRows({}, startRow, endRow);
            });
            connect(m_model, &GraphModel::nodesAboutToBeInsertedInGroup, this, [this](const QUuid parentNodeId, const int groupRow, const int nodeRowStart, const int nodeRowEnd)
            {
                if (parentNodeId != m_targetNodeId)
                    return;

                beginInsertRows(index(groupRow, 0, {}), nodeRowStart, nodeRowEnd);
            });
            connect(m_model, &GraphModel::nodeGroupsInserted, this, [this]{ endInsertRows(); });
            connect(m_model, &GraphModel::nodesInsertedInGroup, this, [this]{ endInsertRows(); });
            connect(m_model, &GraphModel::nodeGroupsAboutToBeRemoved, this, [this](const QUuid nodeId, const int startRow, const int endRow)
            {
                if (nodeId != m_targetNodeId)
                    return;

                beginRemoveRows({}, startRow, endRow);
            });
            connect(m_model, &GraphModel::nodesAboutToBeRemovedFromGroup, this, [this](const QUuid parentNodeId, const int groupRow, const int nodeRowStart, const int nodeRowEnd)
            {
                if (parentNodeId != m_targetNodeId)
                    return;

                beginRemoveRows(index(groupRow, 0, {}), nodeRowStart, nodeRowEnd);
            });
            connect(m_model, &GraphModel::nodeGroupsRemoved, this, [this]{ endRemoveRows(); });
            connect(m_model, &GraphModel::nodesRemovedFromGroup, this, [this]{ endRemoveRows(); });
            connect(m_model, &GraphModel::nodesAboutToMoveGroups, this, [this](const QUuid parentNodeId, const int srcGroupRow, const int srcRowStart, const int srcRowEnd, const int destGroupRow, const int destRowStart)
            {
                if (parentNodeId != m_targetNodeId)
                    return;

                beginMoveRows(index(srcGroupRow, 0, {}), srcRowStart, srcRowEnd, index(destGroupRow, 0, {}), destRowStart);
            });
            connect(m_model, &GraphModel::nodesMovedGroups, this, [this]{ endMoveRows(); });
            connect(m_model, &GraphModel::nodeGroupNameChanged, this, [this](const QUuid parentNodeId, const int groupRow, [[maybe_unused]] const QString&, [[maybe_unused]] const QString&)
            {
                if (parentNodeId != m_targetNodeId)
                    return;

                const auto idx = index(groupRow, 0, {});
                Q_EMIT dataChanged(idx, idx, {static_cast<int>(Role::GroupTitle)});
            });
            connect(m_model, &GraphModel::nodeGroupColorChanged, this, [this](const QUuid parentNodeId, const int groupRow, [[maybe_unused]] const QColor, [[maybe_unused]] const QColor)
            {
                if (parentNodeId != m_targetNodeId)
                    return;

                const auto idx = index(groupRow, 0, {});
                Q_EMIT dataChanged(idx, idx, {static_cast<int>(Role::GroupColor)});
            });
        }
        endResetModel();
        Q_EMIT sourceModelChanged();
    }

    void NodeGroupListProxy::setTargetNodeId(const QUuid targetNodeId)
    {
        if (targetNodeId == m_targetNodeId)
            return;

        beginResetModel();
        m_targetNodeId = targetNodeId;
        endResetModel();
        Q_EMIT targetNodeIdChanged();
    }

    GraphModel* NodeGroupListProxy::sourceModel() const { return m_model; }
    QUuid NodeGroupListProxy::targetNodeId() const { return m_targetNodeId; }

    void NodeGroupListProxy::resetSourceModel()
    {
        beginResetModel();
        std::ignore = m_model ? m_model->disconnect(this) : false;
        m_model = Q_NULLPTR;
        endResetModel();
        Q_EMIT sourceModelChanged();
    }
}
