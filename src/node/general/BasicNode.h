#pragma once
#include "INode.h"

namespace CALUMI::Motion
{
    class BasicNode : public INode
    {
        Q_OBJECT
    public:
        using INode::INode;

        [[nodiscard]] QString title() const override { return tr("Basic Node"); }
        [[nodiscard]] QString subtitle() const override { return tr("Debugging"); }
        [[nodiscard]] QString typeName() const override { return "NT_DEBUG_BASIC"; }
        [[nodiscard]] quint32 type() const override { return NodeType::DEBUG; }
    };
}
