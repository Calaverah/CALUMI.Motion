#include "INode.h"

namespace CALUMI::Motion
{
    INode::INode(GraphModel& graph, const QUuid& nodeId) : QObject(&graph), m_graph(graph), m_nodeId(nodeId)
    {

    }

    INode::~INode() = default;
}
