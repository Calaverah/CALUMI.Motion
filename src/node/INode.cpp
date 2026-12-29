#include "INode.h"

namespace CALUMI::Motion
{
    INode::INode(GraphModel& graph, const QUuid& nodeId, const QUuid& parentId) : QObject(&graph), m_graph(graph), m_nodeId(nodeId), m_parentId(parentId)
    {

    }

    INode::~INode() = default;

    QUuid INode::nodeId() const { return m_nodeId; }
    QUuid INode::parentId() const { return m_parentId; }
    QString INode::nodeGroup() const { return m_group; }

    void INode::setParentId(const QUuid& parentId)
    {
        if (m_parentId == parentId)
            return;

        m_parentId = parentId;
        Q_EMIT parentIdChanged();
    }

    void INode::setGroup(const QString& group)
    {
        if (m_group.compare(group, Qt::CaseInsensitive) == 0)
            return;

        m_group = group;
        Q_EMIT groupChanged();
    }

    void INode::setHidden(const bool hidden)
    {
        if (hidden == m_hidden)
            return;

        m_hidden = hidden;
        Q_EMIT hiddenChanged(m_hidden);
    }

    void INode::setCollapsed(bool collapsed)
    {
        if (collapsed == m_collapsed)
            return;

        m_collapsed = collapsed;
        Q_EMIT collapsedChanged(m_collapsed);
    }

    bool INode::setPosition(const QPointF& pos)
    {
        if (m_position == pos)
            return false;

        m_position = pos;
        return true;
    }

    bool INode::setExpandedPosition(const QPointF& pos)
    {
        if (m_expandedPosition == pos)
            return false;

        m_expandedPosition = pos;
        return true;
    }

    QString INode::generatePortName(const PortType type, const PortId portId, const int index)
    {
        Q_UNUSED(portId);
        Q_UNUSED(index);
        return type == PortType::OUT ? "Out" : "";
    }
}
