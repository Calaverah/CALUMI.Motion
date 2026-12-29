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

    class NodePositionData
    {
    public:
        QPointF nodePosition;
        QPointF expandedNodePosition;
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

        Q_PROPERTY(GraphType graphType READ graphType WRITE setGraphType NOTIFY graphTypeChanged)
    public:
        Q_STATIC_LOGGING_CATEGORY(lcGraphModel, "GraphModel");

        enum class Role
        {
            NodeId = Qt::UserRole + 1,
            NodeType,
            NodeTypeStr,
            NodeTitle,
            NodeSubtitle,
            NodeGroup,
            ChildCount,
            CanHaveChildren,
            NodePosition,
            ExpandedNodePosition,
            NodeDiagnosticLevel,
        };

        enum class GraphType : quint8
        {
            Default         = 0,
            StateMachine    = 1,
            Undefined       = 0xFF
        };

        Q_ENUM(GraphType)

    signals:
        void nodeDataChanged(QUuid nodeId, QList<int> roles);

    public:
        GraphModel(std::unique_ptr<GraphModelStrategy> strategy, const QString& title, QObject* parent = Q_NULLPTR);

        QPointer<INode> createNode(NodeType type, QUuid nodeId = QUuid::createUuid(), QUuid parentId = {});
        bool deleteNode(QUuid nodeId);
        bool reparentNode(QUuid nodeId, QUuid newParentId);

    signals:
        void nodeRowsAboutToBeInserted(QUuid parentNodeId, int startRow, int endRow);
        void nodeRowsInserted(QUuid parentNodeId, int startRow, int endRow);
        void nodeCreated(QUuid nodeId);
        void nodeRowsAboutToBeRemoved(QUuid parentNodeId, int startRow, int endRow);
        void nodeRowsRemoved(QUuid parentNodeId, int startRow, int endRow);
        void nodeDeleted(QUuid nodeId);
        void nodeRowsAboutToMove(QUuid sourceParentId, int sourceRowStart, int sourceRowEnd, QUuid destinationParentId, int destinationRow);
        void nodeRowsMoved(QUuid sourceParentId, int sourceRowStart, int sourceRowEnd, QUuid destinationParentId, int destinationRow);

    public:
        [[nodiscard]] QSet<QUuid> allNodeIds() const;
        [[nodiscard]] QList<QUuid> childNodeIds(QUuid nodeId) const; ///< nodeId == QUuid() will return top level

        [[nodiscard]] INode* node(QUuid nodeId);
        [[nodiscard]] const INode* node(QUuid nodeId) const;

        [[nodiscard]] bool hasNode(QUuid nodeId) const;
        [[nodiscard]] bool haveSameParent(QUuid nodeA, QUuid nodeB) const;

        [[nodiscard]] GraphType subGraphType(QUuid nodeId = {}) const;
        [[nodiscard]] GraphType graphType() const { return subGraphType(); }

        bool setGraphType(GraphType type);

        PropertyList* graphPropertyList() { return subGraphPropertyList({}); }
        PropertyList* subGraphPropertyList(QUuid nodeId);
        PropertyTree* graphPropertyTables() { return subGraphPropertyTables({}); }
        PropertyTree* subGraphPropertyTables(QUuid nodeId);

    signals:
        void subGraphTypeChanged(QUuid parentId, GraphType type);
        void graphTypeChanged();

    private:
        void deleteChildNodes(const INode* nodeObj);

    public:
        [[nodiscard]] QPointF nodePosition(QUuid nodeId);
        [[nodiscard]] QPointF expandedNodePosition(QUuid nodeId);

        bool setNodePosition(QUuid nodeId, const QPointF& position, const QPointF& expandedPosition);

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
        [[nodiscard]] QList<NodeGroup> nodeGroups(QUuid parentId) const;

        bool createNodeGroup(const QString& groupName, QUuid parentId = {});
        bool createNodeGroup(const NodeGroup& nodeGroup, QUuid parentId = {});
        bool deleteNodeGroup(const QString& targetGroupName, QUuid parentId = {});

        bool renameNodeGroup(const QString& targetGroup, const QString& newName, QUuid parentId = {});
        bool setNodeGroupColor(const QString& targetGroup, QColor newColor, QUuid parentId = {});

        bool setNodeGroup(QUuid nodeId, const QString& groupName, bool createGroup = true);
        bool moveNodeGroupRows(QUuid parentNodeId, int srcGroupRow, int srcRowStart, int count, int destGroupRow, int destRowStart);

    private:
        int nodeGroupIndex(QUuid parentNodeId, const QString& groupName);

    signals:
        void nodeGroupsAboutToBeInserted(QUuid parentNodeId, int startRow, int endRow);
        void nodeGroupsInserted(QUuid parentNodeId, int startRow, int endRow);
        void nodeGroupCreated(const NodeGroup& groupData, QUuid parentId);
        void nodeGroupsAboutToBeRemoved(QUuid parentNodeId, int startRow, int endRow);
        void nodeGroupsRemoved(QUuid parentNodeId, int startRow, int endRow);
        void nodeGroupDeleted(QUuid parentNodeId, NodeGroup groupData);

        void nodesAboutToBeInsertedInGroup(QUuid parentNodeId, int groupRow, int nodeRowStart, int nodeRowEnd);
        void nodesInsertedInGroup(QUuid parentNodeId, int groupRow, int nodeRowStart, int nodeRowEnd);
        void nodesAboutToBeRemovedFromGroup(QUuid parentNodeId, int groupRow, int nodeRowStart, int nodeRowEnd);
        void nodesRemovedFromGroup(QUuid parentNodeId, int groupRow, int nodeRowStart, int nodeRowEnd);

        void nodesAboutToMoveGroups(QUuid parentNodeId, int srcGroupRow, int srcRowStart, int srcRowEnd, int destGroupRow, int destRowStart);
        void nodesMovedGroups(QUuid parentNodeId, int srcGroupRow, int srcRowStart, int srcRowEnd, int destGroupRow, int destRowStart);

        void nodeGroupNameChanged(QUuid parentNodeId, int groupRow, const QString& oldName, const QString& newName);
        void nodeGroupColorChanged(QUuid parentNodeId, int groupRow, QColor oldColor, QColor newColor);
    protected:
        [[nodiscard]] const GraphModelStrategy* modelStrategy() const;

    public:
        [[nodiscard]] QJsonObject save() const override { return {}; }
        bool load(const QJsonObject& data) override { return false; }

    private:
        const std::unique_ptr<GraphModelStrategy> m_modelStrategy;
        UniqueIdManager* m_idManager = Q_NULLPTR;
        QHash<QUuid, QPointer<INode>> m_nodeMap;
        QHash<QUuid, QList<QUuid>> m_nodeLineage;
        QHash<QUuid, QList<NodeGroup>> m_nodeGroups;
        QHash<NodeConnection, bool> m_connections; ///< Connection set/map with a bool value for whether the connection is hidden
        GraphType m_graphType = GraphType::Default;

        QPointer<PropertyList> m_graphPropertyList;
        QPointer<PropertyTree> m_graphPropertyTree;
    };

    using GraphType = GraphModel::GraphType;
}
