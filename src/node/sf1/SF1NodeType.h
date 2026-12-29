#pragma once
#include "NodeType.h"
#include "INode.h"
#include "SF1NodeFlags.h"

namespace CALUMI::Motion
{
    class SF1NodeEnumClass
    {
        Q_GADGET
        QML_UNCREATABLE("Cannot create enum parent class")
    public:
        enum SF1NodeType : quint32
        {
            NT_ANIMATION_CORRECTED_NODE = NodeType::SF1 + 1, ///< Unused
            NT_ANIMATION_IMPACT_SELECTOR,
            NT_ANIMATION_NODE,
            NT_ASSIGN_ISTATE,
            NT_ASSIGN_VARIABLE,
            NT_BLEND_NODE,
            NT_BLEND_TREE_EMBEDDED,
            NT_BONE_CONSTRAINT,
            NT_CLONE_POSE,
            NT_CONVERT_BONE_DATA_TO_VARIABLES,
            NT_COPY_BONE_WEIGHTS,
            NT_CRITICALLY_DAMPEN_VARIABLE, ///< Unused
            NT_CUMULATIVE_ANIMATION,
            NT_CURVED_PATH_BLENDER,
            NT_DAMPEN_VARIABLE, ///< Unused
            NT_DIRECT_AT,
            NT_DUAL_DIRECT_AT,
            NT_DYNAMIC_ANIMATION,
            NT_DYNAMIC_GRAPH_REFERENCE,
            NT_EFFECT_SEQUENCE,
            NT_EVALUATE_CONDITION_VARIABLE,
            NT_EVENT_CONTROLLER,
            NT_EVENT_FROM_RANGE, ///< Unused
            NT_EVERY_N_EVENTS_MODIFIER,
            NT_FOOT_IK,
            NT_GAMEBRYO_SEQUENCE,
            NT_GRAPH_REF,
            NT_INVALID, ///< Unused
            NT_LINEAR_VARIABLE,
            NT_LOCOMOTION_BLEND,
            NT_LOOK_AT, ///< Unused
            NT_MASS_SPRING_DAMPEN_VARIABLE,
            NT_MATERIAL_LAYER_SEQUENCE,
            NT_MERGE_NODE,
            NT_MIRROR_MODIFIER,
            NT_MODIFY_GROUP, ///< Unused
            NT_MOMENTUM_ANIMATION,
            NT_MOMENTUM_SWITCHBACK,
            NT_MULTI_FOOT_IK,
            NT_NORMALIZE_ROTATION,
            NT_NUM_ANIMATION_NODES, ///< Unused
            NT_PAIRED_ANIMATION,
            NT_PARTICLE_SEQUENCE,
            NT_PATHING_ANIMATIONS,
            NT_PHYSICS_CONTACT_LISTENER,
            NT_POST_BONE_MODIFIER_CONTROL,
            NT_RAGDOLL, ///< Unused
            NT_RAGDOLL_DRIVE,
            NT_RAGDOLL_GET_UP,
            NT_RANDOM_ANIMATION_NODE,
            NT_RIG_SWITCH,
            NT_ROLLING_BONE, ///< Unused
            NT_ROOT_TWIST,
            NT_ROTATION_VARIABLE,
            NT_SET_ORIENT,
            NT_SET_POS,
            NT_SINGLE_BONE_IK, ///< Unused
            NT_SPEED_SCALE,
            NT_STAGGER_METER,
            NT_STATE_MACHINE_EMBEDDED,
            NT_STATE_VARIABLE_CONTROL,
            NT_SWAP_GRAPH,
            NT_SWITCH_NODE,
            NT_TAG_PROPAGATION,
            NT_TIMER_EVENT,
            NT_TRANSLATION_ADJUSTMENT,
            NT_TWO_BONE_IK,
            NT_VARIABLE_COMBINER,
        };

        Q_ENUM(SF1NodeType)
    };

    typedef SF1NodeEnumClass::SF1NodeType SF1NodeType;

    class SF1Node : public INode
    {
        Q_OBJECT
        Q_PROPERTY(bool nonInstanced READ nonInstanced WRITE setNonInstanced NOTIFY nonInstancedChanged)
        Q_PROPERTY(bool nonInstancedPresent READ nonInstancedPresent NOTIFY nonInstancedChanged)
        Q_PROPERTY(bool useColor READ useColor WRITE setUseColor NOTIFY useColorChanged)
        Q_PROPERTY(bool useColorPresent READ useColorPresent NOTIFY useColorChanged)
        Q_PROPERTY(bool defaultState READ defaultState WRITE setDefaultState NOTIFY defaultStateChanged)
        Q_PROPERTY(bool defaultStatePresent READ defaultStatePresent NOTIFY defaultStateChanged)
        Q_PROPERTY(int userId READ userId WRITE setUserId NOTIFY userIdChanged)
        Q_PROPERTY(bool userIdPresent READ userIdPresent NOTIFY userIdChanged)

        Q_PROPERTY(SF1NodeFlags nodeFlags READ nodeFlags WRITE setNodeFlags NOTIFY nodeFlagsChanged)
    public:
        SF1Node(GraphModel& model, const QUuid& nodeId, const QUuid& parentId);
        ~SF1Node() override = default;

        [[nodiscard]] GameType gameType() const override { return GameType::SF1; }

        [[nodiscard]] bool nonInstanced() const;
        [[nodiscard]] bool nonInstancedPresent() const;
        [[nodiscard]] bool useColor() const;
        [[nodiscard]] bool useColorPresent() const;
        [[nodiscard]] bool defaultState() const;
        [[nodiscard]] bool defaultStatePresent() const;
        [[nodiscard]] int userId() const;
        [[nodiscard]] bool userIdPresent() const;

        void setNonInstanced(bool state);
        void setUseColor(bool state);
        void setDefaultState(bool state);
        void setUserId(int userId);

        void removeNonInstanced();
        void removeUseColor();
        void removeDefaultState();
        void removeUserId();

    signals:
        void nonInstancedChanged();
        void useColorChanged();
        void defaultStateChanged();
        void userIdChanged();

    public:
        [[nodiscard]] SF1NodeFlags nodeFlags() const;
        void setNodeFlags(SF1NodeFlags flags);
        void removeNodeFlags();

    signals:
        void nodeFlagsChanged();

    public:
        [[nodiscard]] PropertyList* propertyList() const override;

    protected:
        QPointer<PropertyList> m_propertyList;
        QPointer<PropertyTree> m_propertyTree;
        SF1NodeFlags m_flags = {};
        int m_divisions = 0;
    private:
        int m_user_id = 0;

        bool m_flags_present : 1 = true;
        bool m_user_id_present : 1 = true;

        bool m_non_instanced : 1 = false;
        bool m_non_instanced_present : 1 = false;

        bool m_use_color : 1 = false;
        bool m_use_color_present : 1 = false;

        bool m_default_state : 1 = false;
        bool m_default_state_present : 1 = false;

        static const QList<PropertyEntry> s_enter_table;
        static const QList<PropertyEntry> s_exit_table;
    };

    const QList<PropertyEntry> SF1Node::s_enter_table = {
        {.tagId = TagId::gen_blank, .allowedTypes = EntryType::STRING},
        {.value = false, .tagId = TagId::gen_noninstanced, .allowedTypes = EntryType::BOOL},
        {.tagId = TagId::gen_enter_events, .allowedTypes = EntryType::EVENT},
        {.tagId = TagId::sf1_payload, .allowedTypes = EntryType::STRING},
    };

    const QList<PropertyEntry> SF1Node::s_exit_table = {
        {.tagId = TagId::gen_blank, .allowedTypes = EntryType::STRING},
        {.value = false, .tagId = TagId::gen_noninstanced, .allowedTypes = EntryType::BOOL},
        {.tagId = TagId::gen_exit_events, .allowedTypes = EntryType::EVENT},
        {.tagId = TagId::sf1_payload, .allowedTypes = EntryType::STRING},
    };
}
