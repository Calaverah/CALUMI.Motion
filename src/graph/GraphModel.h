#pragma once
#include <QColor>

#include "IModelInstance.h"
#include "NodeType.h"
#include "GameType.h"
#include "NodeConnection.h"

namespace CALUMI::Motion
{
    class INode;
    class UniqueIdManager;

    class NodeGroup
    {
    public:
        QString groupName;
        QColor groupColor;
        QList<QUuid> nodeIds;

        bool operator==(const NodeGroup& other) const { return groupName.compare(other.groupName, Qt::CaseInsensitive) == 0; }
        bool operator!=(const NodeGroup& other) const { return !this->operator==(other); }
    };

    class GraphModelStrategy
    {
    public:
        virtual ~GraphModelStrategy() = default;

        [[nodiscard]] virtual QPointer<INode> createNode(const NodeType& type, QUuid nodeId, QUuid parentId) const = 0;
        [[nodiscard]] virtual GameType gameType() const = 0;
    };

    class GraphModel : public IModelInstance
    {
        Q_OBJECT
        QML_ELEMENT
    public:
        Q_STATIC_LOGGING_CATEGORY(lcGraphModel, "GraphModel");

        GraphModel(std::unique_ptr<GraphModelStrategy> strategy, const QString& title, QObject* parent = Q_NULLPTR);

        QPointer<INode> createNode(NodeType type, QUuid nodeId = QUuid::createUuid(), QUuid parentId = {});
        bool deleteNode(QUuid nodeId);
        bool reparentNode(QUuid nodeId, QUuid newParentId);

    signals:
        void nodeAboutToBeCreated(QUuid parentNodeId, int row);
        void nodeCreated(QUuid nodeId);
        void nodeAboutToBeDeleted(QUuid parentNodeId, int row);
        void nodeDeleted(QUuid nodeId);
        void nodeAboutToMove(QUuid nodeId, QUuid sourceParentId, int sourceRow, QUuid destinationParentId, int destinationRow);
        void nodeMoved(QUuid nodeId);

    public:
        [[nodiscard]] QSet<QUuid> allNodeIds() const;
        [[nodiscard]] QList<QUuid> childNodeIds(QUuid nodeId) const; ///< nodeId == QUuid() will return top level

        [[nodiscard]] INode* node(QUuid nodeId);
        [[nodiscard]] const INode* node(QUuid nodeId) const;

        [[nodiscard]] bool hasNode(QUuid nodeId) const;
        [[nodiscard]] bool haveSameParent(QUuid nodeA, QUuid nodeB) const;

    private:
        void deleteChildNodes(const INode* nodeObj);

    public:
        bool addConnection(const NodeConnection& connection);
        bool deleteConnection(const NodeConnection& connection);

        [[nodiscard]] bool canConnect(const NodeConnection& connection) const;
        [[nodiscard]] bool hasConnection(QUuid nodeId, PortId portId) const;

        [[nodiscard]] QSet<NodeConnection> allConnectionIds() const;
        [[nodiscard]] QSet<NodeConnection> allConnectionIds(QUuid nodeId, PortTypes portTypes = PortType::BOTH) const;

    signals:
        void connectionCreated(NodeConnection connection);
        void connectionDeleted(NodeConnection connection);

    public:
        [[nodiscard]] bool hasNodeGroup(const QString& groupName, QUuid parentId = {}) const;
        [[nodiscard]] QList<NodeGroup> nodeGroups(QUuid parentId) const;

        bool createNodeGroup(const QString& groupName, QUuid parentId = {});
        bool createNodeGroup(const NodeGroup& nodeGroup, QUuid parentId = {});
        bool deleteNodeGroup(const QString& targetGroupName, QUuid parentId = {});

        bool setNodeGroup(QUuid nodeId, const QString& groupName, bool createGroup = true);

    signals:
        void nodeGroupAboutToBeCreated(QUuid parentId, int row);
        void nodeGroupCreated(NodeGroup group, QUuid parentId);
        void nodeGroupAboutToBeDeleted(QUuid parentId, int row);
        void nodeGroupDeleted(const QString& groupName, QUuid parentId);
        void nodeGroupChanged(QList<QUuid> nodeIds, const QString& oldGroupName, const QString& newGroupName);

    protected:
        [[nodiscard]] const GraphModelStrategy* modelStrategy() const;

    public:
        [[nodiscard]] QJsonObject save() const override;
        bool load(const QJsonObject& data) override;

    private:
        const std::unique_ptr<GraphModelStrategy> m_modelStrategy;
        UniqueIdManager* m_idManager = Q_NULLPTR;
        QHash<QUuid, QPointer<INode>> m_nodeMap;
        QHash<QUuid, QList<QUuid>> m_nodeLineage;
        QHash<QUuid, QList<NodeGroup>> m_nodeGroups;
        QHash<NodeConnection, bool> m_connections; ///< Connection set/map with a bool value for whether the connection is hidden
    };
}
