#include "SF1AnimationNode.h"

#include "EntryTypes.h"

namespace CALUMI::Motion
{
    SF1AnimationNode::SF1AnimationNode(GraphModel& graph, const QUuid& nodeId, const QUuid& parentId) : SF1Node(graph, nodeId, parentId)
    {
        for (auto& property : s_defaultProperties)
        {
            m_propertyList->addProperty(property);
        }

        connect(m_propertyList, &PropertyList::dataChanged, this, [this](const QModelIndex& topLeft,
        const QModelIndex& bottomRight, const QList<int>& roles)
        {
            const auto tagRow = m_propertyList->propertyEntryIndex(TagId::sf1_tagname);
            if (tagRow < 0 || tagRow >= m_propertyList->rowCount({}))
                return;

            if (tagRow < topLeft.row() || tagRow > bottomRight.row())
                return;

            for (const auto& role : roles)
            {
                if (role == static_cast<int>(PropertyList::Role::Value))
                {
                    Q_EMIT subtitleChanged();
                    return;
                }
            }
        });
    }

    QString SF1AnimationNode::subtitle() const
    {
        return propertyList()->propertyEntry(TagId::sf1_tagname).toString();
    }
}
