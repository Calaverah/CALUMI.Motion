#include "GraphModel.h"

#include "ColorManager.h"
#include "UniqueIdManager.h"
#include "INode.h"

namespace CALUMI::Motion
{
    GraphModel::GraphModel(std::unique_ptr<GraphModelStrategy> strategy, const QString& title, QObject* parent) : IModelInstance(title, parent), m_modelStrategy(std::move(strategy))
    {

    }

    QPointer<INode> GraphModel::createNode(const NodeType type, QUuid nodeId, const QUuid parentId)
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
            m_nodeMap.insert(nodeId, createdNode);

            //fallback removal if node is deleted outside of graph
            connect(createdNode, &QObject::destroyed, this, [this, createdNode]
            {
                if (const auto id = createdNode->nodeId(); m_nodeMap.remove(id))
                {
                    auto& parentLineage = m_nodeLineage[createdNode->m_parentId];
                    parentLineage.removeIf([createdNode](const auto& listId)
                    {
                        return listId == createdNode->nodeId();
                    });
                    Q_EMIT nodeDeleted(id);
                }
            });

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

        Q_EMIT nodeAboutToBeDeleted(node->m_parentId, static_cast<int>(nodeRow));

        parentLineage.remove(nodeRow);
        deleteChildNodes(node);
        node->deleteLater();

        Q_EMIT nodeDeleted(nodeId);
        return true;
    }

    bool GraphModel::reparentNode(const QUuid nodeId, QUuid newParentId)
    {
        newParentId = m_nodeMap.contains(newParentId) ? newParentId : QUuid{};

        const auto childNode = node(nodeId);
        if (!childNode)
            return false;

        if (newParentId == childNode->m_parentId)
            return false;

        auto& oldLineage = m_nodeLineage[childNode->m_parentId];
        const auto oldRow = oldLineage.indexOf(nodeId);

        if (oldRow < 0 || oldRow >= oldLineage.count())
            return false;

        auto& newLineage = m_nodeLineage[newParentId];
        const auto newRow = newLineage.count();

        Q_EMIT nodeAboutToMove(nodeId, childNode->m_parentId, static_cast<int>(oldRow), newParentId, static_cast<int>(newRow));

        oldLineage.remove(oldRow);
        childNode->m_parentId = newParentId;
        newLineage.append(nodeId);

        Q_EMIT nodeMoved(nodeId);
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

    bool GraphModel::hasNodeGroup(const QString& groupName, const QUuid parentId) const
    {
        if (!m_nodeGroups.contains(parentId))
            return false;

        const auto& groups = m_nodeGroups.value(parentId);

        return std::ranges::any_of(groups,
            [&groupName](const auto& group)
            {
                return group.groupName.compare(groupName, Qt::CaseInsensitive) == 0;
            });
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
        if (hasNodeGroup(nodeGroup.groupName, parentId))
            return false;

        auto& groupList = m_nodeGroups[parentId];
        groupList.append(nodeGroup);
        Q_EMIT nodeGroupCreated(nodeGroup, parentId);
        return true;
    }

    bool GraphModel::deleteNodeGroup(const QString& targetGroupName, const QUuid parentId)
    {
        if (!hasNodeGroup(targetGroupName, parentId))
            return false;

        auto& groupList = m_nodeGroups[parentId];
        int groupIndex = -1;

        for (int i = 0; i < groupList.count(); i++)
        {
            if (groupList.at(i).groupName.compare(targetGroupName, Qt::CaseInsensitive) == 0)
            {
                groupIndex = i;
                break;
            }
        }

        if (groupIndex < 0)
            return false;

        Q_EMIT nodeGroupAboutToBeDeleted(parentId, groupIndex);

        const auto& lineage = m_nodeLineage[parentId];

        QList<QUuid> nodeIds;
        nodeIds.reserve(lineage.size());

        for (const auto& childId : lineage)
        {
            if (const auto childNode = node(childId))
            {
                childNode->m_group = "";
                nodeIds.append(childId);
            }
        }

        nodeIds.shrink_to_fit();

        Q_EMIT nodeGroupChanged(nodeIds, targetGroupName, "");

        groupList.remove(groupIndex);

        Q_EMIT nodeGroupDeleted(targetGroupName, parentId);
        return true;
    }

    bool GraphModel::setNodeGroup(QUuid nodeId, const QString& groupName, const bool createGroup)
    {
        const auto nodeObj = node(nodeId);

        if (!nodeObj)
            return false;

        if (!hasNodeGroup(groupName, nodeObj->m_parentId))
        {
            if (!createGroup || !createNodeGroup(groupName, nodeObj->m_parentId))
                return false;
        }

        const auto oldGroup = nodeObj->m_group;

        if (oldGroup == groupName)
            return false;

        nodeObj->m_group = groupName;
        Q_EMIT nodeGroupChanged({nodeId}, oldGroup, groupName);
        return true;
    }

    const GraphModelStrategy* GraphModel::modelStrategy() const
    {
        if (m_modelStrategy)
            return m_modelStrategy.get();

        qCCritical(lcGraphModel()) << " m_modelStrategy is null";
        return Q_NULLPTR;
    }
}
