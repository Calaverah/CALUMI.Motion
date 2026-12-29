#include "SF1NodeType.h"

namespace CALUMI::Motion
{
    SF1Node::SF1Node(GraphModel& model, const QUuid& nodeId, const QUuid& parentId) : INode(model, nodeId, parentId)
    {
        m_propertyList = new PropertyList(this);
        m_propertyTree = new PropertyTree(this);
        const bool stateMatch = m_graph.subGraphType(parentId) == GraphType::StateMachine;
        m_propertyTree->addTable(0, s_enter_table, TagId::gen_enter_events, stateMatch);
        m_propertyTree->addTable(1, s_exit_table, TagId::gen_exit_events, stateMatch);

        connect(&model, &GraphModel::subGraphTypeChanged, this, [this](const QUuid pId, const GraphType type)
        {
            if (pId != this->parentId())
                return;

            const bool state = type == GraphType::StateMachine;
            m_propertyTree->setTableState(state, TagDictionary::Tag(TagId::gen_enter_events), true);
            m_propertyTree->setTableState(state, TagDictionary::Tag(TagId::gen_exit_events), true);
        });

        connect(this, &INode::parentIdChanged, this, [this]
        {
            const bool state = m_graph.subGraphType(this->parentId()) == GraphType::StateMachine;
            m_propertyTree->setTableState(state, TagDictionary::Tag(TagId::gen_enter_events), true);
            m_propertyTree->setTableState(state, TagDictionary::Tag(TagId::gen_exit_events), true);
        });
    }

    bool SF1Node::nonInstanced() const { return m_non_instanced; }
    bool SF1Node::nonInstancedPresent() const { return m_non_instanced_present; }

    bool SF1Node::defaultState() const { return m_default_state; }
    bool SF1Node::defaultStatePresent() const { return m_default_state_present; }

    bool SF1Node::useColor() const { return m_use_color; }
    bool SF1Node::useColorPresent() const { return m_use_color_present; }

    int SF1Node::userId() const { return m_user_id; }
    bool SF1Node::userIdPresent() const { return m_user_id_present; }

    void SF1Node::setNonInstanced(const bool state)
    {
        m_non_instanced_present = true;
        m_non_instanced = state;
        Q_EMIT nonInstancedChanged();
    }

    void SF1Node::setUseColor(const bool state)
    {
        m_use_color_present = true;
        m_use_color = state;
        Q_EMIT useColorChanged();
    }

    void SF1Node::setDefaultState(const bool state)
    {
        m_default_state_present = true;
        m_default_state = state;
        Q_EMIT defaultStateChanged();
    }

    void SF1Node::setUserId(const int userId)
    {
        m_user_id_present = true;
        m_user_id = userId;
        Q_EMIT userIdChanged();
    }

    void SF1Node::removeNonInstanced()
    {
        m_non_instanced_present = false;
        Q_EMIT nonInstancedChanged();
    }

    void SF1Node::removeUseColor()
    {
        m_use_color_present = false;
        Q_EMIT useColorChanged();
    }

    void SF1Node::removeDefaultState()
    {
        m_default_state_present = false;
        Q_EMIT defaultStateChanged();
    }

    void SF1Node::removeUserId()
    {
        m_user_id_present = false;
        Q_EMIT userIdChanged();
    }

    SF1NodeFlags SF1Node::nodeFlags() const { return m_flags; }

    void SF1Node::setNodeFlags(const SF1NodeFlags flags)
    {
        m_flags_present = true;
        m_flags = flags;
        Q_EMIT nodeFlagsChanged();
    }

    void SF1Node::removeNodeFlags()
    {
        m_flags_present = false;
        Q_EMIT nodeFlagsChanged();
    }

    PropertyList* SF1Node::propertyList() const { return m_propertyList; }
}
