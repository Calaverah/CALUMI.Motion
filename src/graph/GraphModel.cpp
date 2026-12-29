#include "GraphModel.h"
#include "GraphModel.h"

#include "ColorManager.h"
#include "UniqueIdManager.h"
#include "INode.h"

namespace CALUMI::Motion
{
    GraphModel::GraphModel(std::unique_ptr<GraphModelStrategy> strategy, const QString& title, QObject* parent)
    : IModelInstance(title, parent), m_modelStrategy(std::move(strategy)), m_graphPropertyList(new PropertyList(this)), m_graphPropertyTree(new PropertyTree(this))
    {
        connect(this, &GraphModel::nodeRowsInserted, this, [this](const QUuid parentNodeId, int, int)
        {
            Q_EMIT nodeDataChanged(parentNodeId, {static_cast<int>(Role::ChildCount)});
        });

        connect(this, &GraphModel::nodeRowsRemoved, this, [this](const QUuid parentNodeId, int, int)
        {
            Q_EMIT nodeDataChanged(parentNodeId, {static_cast<int>(Role::ChildCount)});
        });

        connect(this, &GraphModel::nodeRowsMoved, this, [this](const QUuid srcId, int, int, const QUuid destId, int)
        {
            Q_EMIT nodeDataChanged(srcId, {static_cast<int>(Role::ChildCount)});
            Q_EMIT nodeDataChanged(destId, {static_cast<int>(Role::ChildCount)});
        });
    }

    QPointer<INode> GraphModel::createNode(const NodeType type, QUuid nodeId, QUuid parentId)
    {
        const auto strat = modelStrategy();
        if (!strat)
        {
            qCCritical(lcGraphModel()) << " could not create node due to missing model strategy...";
            return {};
        }

        nodeId = m_idManager->createId(nodeId);

        if (m_nodeMap.contains(nodeId))
        {
            qCCritical(lcGraphModel()) << " unregistered nodeId already exists... Unique id will be created";

            while (m_nodeMap.contains(nodeId))
                nodeId = m_idManager->createId(nodeId);
        }

        if (const auto createdNode = strat->createNode(type, nodeId, parentId))
        {
            nodeId = createdNode->nodeId();
            parentId = createdNode->parentId();
            auto& parentLineage = m_nodeLineage[parentId];
            const int row = static_cast<int>(parentLineage.count());

            Q_EMIT nodeRowsAboutToBeInserted(parentId, row, row);
            m_nodeMap.insert(nodeId, createdNode);
            parentLineage.append(nodeId);
            Q_EMIT nodeRowsInserted(parentId, row, row);

            //fallback removal if node is deleted outside of graph
            connect(createdNode, &QObject::destroyed, this, [this, nodeId, parentId]
            {
                if (m_nodeMap.remove(nodeId))
                {
                    auto& pLineage = m_nodeLineage[parentId];
                    pLineage.removeIf([nodeId](const auto& listId)
                    {
                        return listId == nodeId;
                    });
                    Q_EMIT nodeDeleted(nodeId);
                }
            });

            connect(createdNode, &INode::groupChanged, this, [this, nodeId]
            {
                Q_EMIT nodeDataChanged(nodeId, {static_cast<int>(Role::NodeGroup)});
            });

            connect(createdNode, &INode::titleChanged, this, [this, nodeId]
            {
                Q_EMIT nodeDataChanged(nodeId, {static_cast<int>(Role::NodeTitle)});
            });

            connect(createdNode, &INode::subtitleChanged, this, [this, nodeId]
            {
                Q_EMIT nodeDataChanged(nodeId, {static_cast<int>(Role::NodeSubtitle)});
            });

            connect(createdNode, &INode::typeChanged, this, [this, nodeId]
            {
                Q_EMIT nodeDataChanged(nodeId, {
                    static_cast<int>(Role::NodeType),
                    static_cast<int>(Role::NodeTypeStr),
                    static_cast<int>(Role::CanHaveChildren)
                });
            });

            if (createdNode->canHaveChildren())
                m_nodeGroups.insert(nodeId, {{.groupName = "", .groupColor = {}} });

            Q_EMIT nodeCreated(createdNode->nodeId());
            return createdNode;
        }

        return Q_NULLPTR;
    }

    bool GraphModel::deleteNode(const QUuid nodeId)
    {
        if (!m_nodeMap.contains(nodeId))
            return false;

        const auto node = m_nodeMap.value(nodeId);

        if (!node)
            return false;

        auto& parentLineage = m_nodeLineage[node->m_parentId];
        const auto nodeRow = parentLineage.indexOf(nodeId);

        if (nodeRow < 0 || nodeRow >= parentLineage.count())
            return false;

        Q_EMIT nodeRowsAboutToBeRemoved(node->m_parentId, static_cast<int>(nodeRow), static_cast<int>(nodeRow));

        parentLineage.remove(nodeRow);
        deleteChildNodes(node);
        m_nodeMap.remove(nodeId);
        node->deleteLater();

        Q_EMIT nodeRowsRemoved(node->m_parentId, static_cast<int>(nodeRow), static_cast<int>(nodeRow));
        Q_EMIT nodeDeleted(nodeId);
        return true;
    }

    bool GraphModel::reparentNode(const QUuid nodeId, QUuid newParentId)
    {
        newParentId = m_nodeMap.contains(newParentId) ? newParentId : QUuid{};

        const auto childNode = node(nodeId);
        if (!childNode)
            return false;

        const auto oldParentId = childNode->m_parentId;

        if (newParentId == oldParentId)
            return false;

        auto& oldLineage = m_nodeLineage[oldParentId];
        const auto oldRow = oldLineage.indexOf(nodeId);

        if (oldRow < 0 || oldRow >= oldLineage.count())
            return false;

        auto& newLineage = m_nodeLineage[newParentId];
        const auto newRow = newLineage.count();

        Q_EMIT nodeRowsAboutToMove(oldParentId, static_cast<int>(oldRow), static_cast<int>(oldRow), newParentId, static_cast<int>(newRow));

        oldLineage.remove(oldRow);
        childNode->m_parentId = newParentId;
        newLineage.append(nodeId);

        Q_EMIT nodeRowsMoved(childNode->m_parentId, static_cast<int>(oldRow), static_cast<int>(oldRow), newParentId, static_cast<int>(newRow));
        return true;
    }

    void GraphModel::deleteChildNodes(const INode* nodeObj)
    {
        if (!nodeObj)
            return;

        for (const auto& childNodeId : m_nodeLineage[nodeObj->nodeId()])
        {
            if (const auto childNode = node(childNodeId))
            {
                deleteChildNodes(childNode);
                m_nodeMap.take(childNode->nodeId())->deleteLater();
                Q_EMIT nodeDeleted(childNodeId);
            }
        }
        //Unsure if needed
        //Q_EMIT nodeDataChanged(nodeObj->m_nodeId, {static_cast<int>(Role::ChildCount)});
    }

    QPointF GraphModel::nodePosition(const QUuid nodeId)
    {
        if (const auto nodePtr = node(nodeId))
            return nodePtr->position();

        return {};
    }

    QPointF GraphModel::expandedNodePosition(const QUuid nodeId)
    {
        if (const auto nodePtr = node(nodeId))
            return nodePtr->expandedPosition();

        return {};
    }

    bool GraphModel::setNodePosition(const QUuid nodeId, const QPointF& position, const QPointF& expandedPosition)
    {
        const auto nodePtr = node(nodeId);

        if (!nodePtr)
            return false;

        QList<int> roles;

        if (nodePtr->setPosition(position))
            roles.append(static_cast<int>(Role::NodePosition));

        if (nodePtr->setExpandedPosition(expandedPosition))
            roles.append(static_cast<int>(Role::ExpandedNodePosition));

        if (roles.isEmpty())
            return false;

        Q_EMIT nodeDataChanged(nodeId, roles);
        return true;
    }

    bool GraphModel::addConnection(const NodeConnection& connection)
    {
        if (canConnect(connection))
        {
            m_connections.insert(connection, false);
            Q_EMIT connectionCreated(connection);
            return true;
        }
        return false;
    }

    bool GraphModel::deleteConnection(const NodeConnection& connection)
    {
        const bool output = m_connections.remove(connection);

        if (output)
            Q_EMIT connectionDeleted(connection);

        return output;
    }

    QSet<QUuid> GraphModel::allNodeIds() const
    {
        return {m_nodeMap.keyBegin(), m_nodeMap.keyEnd()};
    }

    QList<QUuid> GraphModel::childNodeIds(const QUuid nodeId) const
    {
        return m_nodeLineage.value(nodeId);
    }

    INode* GraphModel::node(const QUuid nodeId)
    {
        return hasNode(nodeId) ? m_nodeMap.value(nodeId) : Q_NULLPTR;
    }

    const INode* GraphModel::node(const QUuid nodeId) const
    {
        return hasNode(nodeId) ? m_nodeMap.value(nodeId) : Q_NULLPTR;
    }

    bool GraphModel::hasNode(const QUuid nodeId) const
    {
        return m_nodeMap.contains(nodeId);
    }

    bool GraphModel::haveSameParent(const QUuid nodeA, const QUuid nodeB) const
    {
        const auto objectA = node(nodeA);
        const auto objectB = node(nodeB);

        if (!objectA || !objectB)
            return false;

        return objectA->m_parentId == objectB->m_parentId;
    }

    GraphType GraphModel::subGraphType(const QUuid nodeId) const
    {
        if (nodeId == QUuid())
            return m_graphType;

        if (const auto nodePtr = node(nodeId))
            return nodePtr->subGraphType();

        return GraphType::Undefined;
    }

    bool GraphModel::setGraphType(const GraphType type)
    {
        if (type == m_graphType)
            return false;

        m_graphType = type;
        Q_EMIT graphTypeChanged();
        Q_EMIT subGraphTypeChanged({}, m_graphType);
        return true;
    }

    PropertyList* GraphModel::subGraphPropertyList(const QUuid nodeId)
    {
        if (nodeId == QUuid())
            return m_graphPropertyList;

        if (const auto nodePtr = node(nodeId))
            return nodePtr->subGraphPropertyList();

        return Q_NULLPTR;
    }

    PropertyTree* GraphModel::subGraphPropertyTables(const QUuid nodeId)
    {
        if (nodeId == QUuid())
            return m_graphPropertyTree;

        if (const auto nodePtr = node(nodeId))
            return nodePtr->subGraphPropertyTables();

        return Q_NULLPTR;
    }

    bool GraphModel::canConnect(const NodeConnection& connection) const
    {
        const auto objectIn = node(connection.toNodeId);
        const auto objectOut = node(connection.fromNodeId);

        if (!objectIn || !objectOut)
            return false;

        if (objectIn->m_parentId != objectOut->m_parentId)
            return false;

        const auto portsIn = objectIn->portList(PortType::IN);
        const auto portsOut = objectOut->portList(PortType::OUT);

        return portsIn->hasPort(connection.toPortId)
            && portsOut->hasPort(connection.fromPortId)
            && !std::ranges::any_of(m_connections.keys(), [&connection](const auto& cId)
                {
                    return (cId.toNodeId == connection.toNodeId     && cId.toPortId == connection.toPortId)
                        || (cId.fromNodeId == connection.fromNodeId && cId.fromPortId == connection.fromPortId);
                });
    }

    bool GraphModel::hasConnection(QUuid nodeId, PortId portId) const
    {
        return std::ranges::any_of(m_connections.keys(), [&nodeId, portId](const auto& connection)
        {
            return (connection.toNodeId == nodeId && connection.toPortId == portId) || (connection.fromNodeId == nodeId && connection.fromPortId == portId);
        });
    }

    QSet<NodeConnection> GraphModel::allConnectionIds() const
    {
        return {m_connections.keyBegin(), m_connections.keyEnd()};
    }

    QSet<NodeConnection> GraphModel::allConnectionIds(const QUuid nodeId, const PortTypes portTypes) const
    {
        QSet<NodeConnection> output;
        output.reserve(m_connections.size());
        for (const auto& connection : m_connections.keys())
        {
            if ((portTypes.testFlag(PortType::IN) && connection.toNodeId == nodeId) ||  (portTypes.testFlag(PortType::OUT) && connection.fromNodeId == nodeId))
                output.insert(connection);
        }
        output.squeeze();
        return output;
    }

    QList<NodeGroup> GraphModel::nodeGroups(const QUuid parentId) const
    {
        return m_nodeGroups[parentId];
    }

    bool GraphModel::createNodeGroup(const QString& groupName, const QUuid parentId)
    {
        return createNodeGroup({.groupName = groupName, .groupColor = ColorManager::generateBrightColor()}, parentId);
    }

    bool GraphModel::createNodeGroup(const NodeGroup& nodeGroup, const QUuid parentId)
    {
        if (nodeGroupIndex(parentId, nodeGroup.groupName) >= 0)
            return false;

        auto& groupList = m_nodeGroups[parentId];
        Q_EMIT nodeGroupsAboutToBeInserted(parentId, static_cast<int>(groupList.count()), static_cast<int>(groupList.count()));
        groupList.append(nodeGroup);
        Q_EMIT nodeGroupsInserted(parentId, static_cast<int>(groupList.count()), static_cast<int>(groupList.count()));
        Q_EMIT nodeGroupCreated(nodeGroup, parentId);
        return true;
    }

    bool GraphModel::deleteNodeGroup(const QString& targetGroupName, const QUuid parentId)
    {
        if (targetGroupName.isEmpty() || nodeGroupIndex(parentId, targetGroupName) < 0)
            return false;

        const int groupIndex = nodeGroupIndex(parentId, targetGroupName);

        if (groupIndex < 0)
            return false;

        auto& groupList = m_nodeGroups[parentId];

        if (const auto movedNodeIds = groupList.at(groupIndex).nodeIds; !movedNodeIds.isEmpty())
        {
            const auto destGroupIndex = nodeGroupIndex(parentId, "");

            if (destGroupIndex < 0)
            {
                qCCritical(lcGraphModel) << Q_FUNC_INFO << " missing NONE node group container";
                return false;
            }

            moveNodeGroupRows(parentId, groupIndex, 0, static_cast<int>(movedNodeIds.count()), destGroupIndex, static_cast<int>(groupList.at(destGroupIndex).nodeIds.count()));
        }

        Q_EMIT nodeGroupsAboutToBeRemoved(parentId, groupIndex, groupIndex);
        const auto removedGroup = groupList.takeAt(groupIndex);
        Q_EMIT nodeGroupsRemoved(parentId, groupIndex, groupIndex);
        Q_EMIT nodeGroupDeleted(parentId, removedGroup);
        return true;
    }

    bool GraphModel::renameNodeGroup(const QString& targetGroup, const QString& newName, const QUuid parentId)
    {
        if (targetGroup.isEmpty() || newName.isEmpty() || targetGroup.compare(newName, Qt::CaseInsensitive) == 0)
            return false;

        const auto groupIndex = nodeGroupIndex(parentId, targetGroup);

        if (groupIndex <  0)
            return false;

        if (nodeGroupIndex(parentId, newName) >= 0)
            return false;

        auto& groupData = m_nodeGroups[parentId][groupIndex];
        groupData.groupName = newName;

        Q_EMIT nodeGroupNameChanged(parentId, groupIndex, targetGroup, newName);
        return true;
    }

    bool GraphModel::setNodeGroupColor(const QString& targetGroup, const QColor newColor, const QUuid parentId)
    {
        const auto groupIndex = nodeGroupIndex(parentId, targetGroup);

        if (groupIndex < 0)
            return false;

        if (!newColor.isValid())
            return false;

        auto& groupData = m_nodeGroups[parentId][groupIndex];
        const auto oldColor = groupData.groupColor;

        if (oldColor == newColor)
            return false;

        groupData.groupColor = newColor;
        Q_EMIT nodeGroupColorChanged(parentId, groupIndex, oldColor, newColor);
        return true;
    }

    bool GraphModel::setNodeGroup(const QUuid nodeId, const QString& groupName, const bool createGroup)
    {
        const auto nodeObj = node(nodeId);

        if (!nodeObj)
            return false;

        const auto& groupList = m_nodeGroups[nodeObj->m_parentId];

        const auto oldIndex = nodeGroupIndex(nodeObj->m_parentId, nodeObj->m_group);
        if (oldIndex < 0)
        {
            qCCritical(lcGraphModel) << Q_FUNC_INFO << " while attempting to set group, index for current group: " << nodeObj->m_group << "[" << nodeObj->m_parentId << "] for node: " << nodeId << " could not be found";
            return false;
        }

        auto newIndex = nodeGroupIndex(nodeObj->m_parentId, groupName);

        if (newIndex < 0)
        {
            if (!createGroup || createNodeGroup(groupName, nodeObj->m_parentId))
                return false;
        }

        newIndex = nodeGroupIndex(nodeObj->m_parentId, groupName);

        if (newIndex < 0)
        {
            qCCritical(lcGraphModel) << Q_FUNC_INFO << " while attempting to set group, index for newly created group: " << groupName << "[" << nodeObj->m_parentId << "] for node: " << nodeId << " could not be found";
            return false;
        }

        const auto nodeSrcIndex = groupList.at(oldIndex).nodeIds.indexOf(nodeId);

        if (nodeSrcIndex < 0)
        {
            qCCritical(lcGraphModel) << Q_FUNC_INFO << " while attempting to set group, index for node: " << nodeId << "[" << nodeObj->m_parentId << "] could not be found";
            return false;
        }

        const auto nodeDestIndex = groupList.at(newIndex).nodeIds.count();
        return moveNodeGroupRows(nodeObj->m_parentId, oldIndex, static_cast<int>(nodeSrcIndex), 1, newIndex, static_cast<int>(nodeDestIndex));
    }

    bool GraphModel::moveNodeGroupRows(const QUuid parentNodeId, const int srcGroupRow, const int srcRowStart, const int count,
                                       const int destGroupRow, const int destRowStart)
    {
        if (!m_nodeGroups.contains(parentNodeId) || count <= 0)
            return false;

        auto& groupList = m_nodeGroups[parentNodeId];

        if (srcGroupRow < 0 || srcGroupRow >= groupList.count())
            return false;
        if (destGroupRow < 0 || destGroupRow >= groupList.count())
            return false;

        auto& srcGroupNodes = groupList[srcGroupRow].nodeIds;
        auto& destGroupNodes = groupList[destGroupRow].nodeIds;
        const auto destGroupName = groupList[destGroupRow].groupName;

        if (srcRowStart < 0 || srcRowStart + count > srcGroupNodes.count())
            return false;

        if (destRowStart < 0 || destRowStart > destGroupNodes.count())
            return false;

        const bool sameParent = srcGroupRow == destGroupRow;

        if (sameParent && destRowStart >= srcRowStart && destRowStart <= srcRowStart + count)
            return false;

        const int finalIndex = sameParent && destRowStart > srcRowStart ? destRowStart - count : destRowStart;

        Q_EMIT nodesAboutToMoveGroups(parentNodeId, srcGroupRow, srcRowStart, srcRowStart + count - 1, destGroupRow, destRowStart);

        QList<QUuid> movedNodeIds;
        movedNodeIds.reserve(count);

        for (int i = 0; i < count; i++)
        {
            const auto nodeId = srcGroupNodes.takeAt(i);

            if (const auto nodePtr = node(nodeId))
                nodePtr->setGroup(destGroupName);

            movedNodeIds.append(nodeId);
        }

        for (int i = 0; i < count; i++)
            destGroupNodes.insert(i + finalIndex, movedNodeIds.at(i));

        Q_EMIT nodesMovedGroups(parentNodeId, srcGroupRow, srcRowStart, srcRowStart + count - 1, destGroupRow, destRowStart);
        return true;
    }

    int GraphModel::nodeGroupIndex(const QUuid parentNodeId, const QString& groupName)
    {
        if (!m_nodeGroups.contains(parentNodeId))
            return -1;

        const auto& groupList = m_nodeGroups[parentNodeId];
        for (int i = 0; i < groupList.count(); i++)
        {
            if (groupList.at(i).groupName.compare(groupName, Qt::CaseInsensitive) == 0)
                return i;
        }
        return -1;
    }

    const GraphModelStrategy* GraphModel::modelStrategy() const
    {
        if (m_modelStrategy)
            return m_modelStrategy.get();

        qCCritical(lcGraphModel()) << " m_modelStrategy is null";
        return Q_NULLPTR;
    }
}
