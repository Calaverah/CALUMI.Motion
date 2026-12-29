#pragma once

#include "GraphModel.h"
#include "NodeType.h"
#include "PortList.h"

namespace CALUMI::Motion
{
    /**
     * @brief Abstract node model with basic data methods
     * @details
     */
    class INode : public QObject
    {
        Q_OBJECT
        QML_UNCREATABLE("Cannot create an abstract node element")

        Q_PROPERTY(GameType gameType READ gameType NOTIFY gameTypeChanged)
        Q_PROPERTY(QString gameTypeStr READ gameTypeStr NOTIFY gameTypeChanged)

        Q_PROPERTY(bool hidden READ hidden WRITE setHidden NOTIFY hiddenChanged)
        Q_PROPERTY(bool collapsed READ collapsed WRITE setCollapsed NOTIFY collapsedChanged)
        Q_PROPERTY(QString title READ title WRITE setTitle NOTIFY titleChanged)
        Q_PROPERTY(QString subtitle READ subtitle WRITE setSubtitle NOTIFY subtitleChanged)
        Q_PROPERTY(QString typeName READ typeName NOTIFY typeChanged)
        Q_PROPERTY(quint32 type READ type NOTIFY typeChanged)
        Q_PROPERTY(bool canHaveChildren READ canHaveChildren NOTIFY typeChanged)
        Q_PROPERTY(GraphType subGraphType READ subGraphType NOTIFY typeChanged)
        Q_PROPERTY(QString nodeGroup READ nodeGroup NOTIFY groupChanged)
        Q_PROPERTY(QUuid parentId READ parentId NOTIFY parentIdChanged)

        Q_PROPERTY(PortList* inPorts READ inPortListPtr CONSTANT)
        Q_PROPERTY(PortList* outPorts READ outPortListPtr CONSTANT)
        Q_PROPERTY(PropertyList* propertyList READ propertyList CONSTANT)
        Q_PROPERTY(PropertyTree* propertyTables READ propertyTables CONSTANT)
        Q_PROPERTY(PropertyList* subGraphPropertyList READ subGraphPropertyList CONSTANT)
        Q_PROPERTY(PropertyTree* subGraphPropertyTables READ subGraphPropertyTables CONSTANT)

    public:
        explicit INode(GraphModel& graph, const QUuid& nodeId, const QUuid& parentId);
        ~INode() override;

        [[nodiscard]] virtual QUuid nodeId() const;
        [[nodiscard]] virtual QUuid parentId() const;
        [[nodiscard]] virtual QString nodeGroup() const;

        [[nodiscard]] virtual GameType gameType() const { return GameType::NONE; }
        [[nodiscard]] virtual QString gameTypeStr() const { return gameTypeToStr(gameType()); }

    private:
        void setParentId(const QUuid& parentId);
        void setGroup(const QString& group);

    signals:
        void parentIdChanged();
        void groupChanged();
        void gameTypeChanged(GameType oldType, GameType newType);

///< @name Node State
///< {
    public:
        [[nodiscard]] virtual bool hidden() const { return m_hidden; }
        [[nodiscard]] virtual bool collapsed() const { return m_collapsed; }

        virtual void setHidden(bool hidden);
        virtual void setCollapsed(bool collapsed);
    signals:
        void hiddenChanged(bool hidden);
        void collapsedChanged(bool collapsed);
///< }
///< @name Node Type
///< {
    public:
        [[nodiscard]] virtual QString title() const = 0;
        [[nodiscard]] virtual QString subtitle() const = 0;
        [[nodiscard]] virtual QString typeName() const = 0;
        [[nodiscard]] virtual quint32 type() const = 0;

        virtual bool setTitle(const QString& newTitle) { return false; }
        virtual bool setSubtitle(const QString& newSubtitle) { return false; }
        virtual bool setType(quint32 newType) { return false; }
    signals:
        void titleChanged();
        void subtitleChanged();
        void typeChanged();
///< }
///< @name Node Transform
///< {
    public:
        [[nodiscard]] virtual QPointF position() const { return m_position; }
        [[nodiscard]] virtual QPointF expandedPosition() const { return m_expandedPosition; }
    private:
        virtual bool setPosition(const QPointF& pos);
        virtual bool setExpandedPosition(const QPointF& pos);
///< }
///< @name Port Data
///< {
    public:
        [[nodiscard]] virtual PortId nextPortId() const { return InvalidPortId; }
        [[nodiscard]] virtual PortId peekNextPortId() const { return nextPortId(); }

        [[nodiscard]] virtual QString generatePortName(PortType type, PortId portId, int index);

        [[nodiscard]] virtual PortList* portList(PortType type) const { return Q_NULLPTR; }

    private:
        [[nodiscard]] PortList* inPortListPtr() const { return portList(PortType::IN); }
        [[nodiscard]] PortList* outPortListPtr() const { return portList(PortType::OUT); }

    signals:
        void portListPtrChanged(PortTypes types);

///< }
///< @name Node Properties
///< {
    public:
        [[nodiscard]] virtual PropertyList* propertyList() const { return Q_NULLPTR; }
        [[nodiscard]] virtual PropertyTree* propertyTables() const { return Q_NULLPTR; }
        [[nodiscard]] virtual PropertyList* subGraphPropertyList() const { return Q_NULLPTR; }
        [[nodiscard]] virtual PropertyTree* subGraphPropertyTables() const { return Q_NULLPTR; }
///< }
///< @name Node Children
///< {
    public:
        [[nodiscard]] virtual bool canHaveChildren() const { return false; }
        [[nodiscard]] virtual GraphType subGraphType() const { return GraphType::Undefined; }

///< }
    private:
        friend class GraphModel;
    protected:
        const GraphModel& m_graph;
    private:
        const QUuid m_nodeId;
        QUuid m_parentId;
        QString m_group;
        QPointF m_position = {};
        QPointF m_expandedPosition = {};
        bool m_collapsed = false;
        bool m_hidden = false;
    };
}
