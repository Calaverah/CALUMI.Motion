#pragma once
#include "INode.h"
#include "SF1NodeType.h"

namespace CALUMI::Motion
{
    class SF1AnimationNode final : public SF1Node
    {
        Q_OBJECT
    public:
        explicit SF1AnimationNode(GraphModel& graph, const QUuid& nodeId, const QUuid& parentId);
        ~SF1AnimationNode() override = default;

        [[nodiscard]] QString title() const override { return tr("Animation"); }
        [[nodiscard]] QString subtitle() const override;
        [[nodiscard]] QString typeName() const override { return QStringLiteral("NT_ANIMATION_NODE"); }
        [[nodiscard]] quint32 type() const override { return SF1NodeType::NT_ANIMATION_NODE; }

    private:
        static const QList<PropertyEntry> s_defaultProperties;
    };

    const QList<PropertyEntry> SF1AnimationNode::s_defaultProperties = {
        {.tagId = TagId::sf1_tagname, .allowedTypes = EntryType::STRING},
        {.tagId = TagId::sf1_sync_system, .allowedTypes = EntryType::SYNCSYS},
        {.value = false, .tagId = TagId::sf1_sync_slave, .allowedTypes = EntryType::BOOL},
        {.tagId = TagId::sf1_send_event_on_end, .allowedTypes = EntryType::EVENT},
        {.tagId = TagId::sf1_state_var, .allowedTypes = EntryType::VAR_INT},
        {.tagId = TagId::sf1_state_var_ref_count, .allowedTypes = EntryType::VAR_INT},
        {.value = true, .tagId = TagId::sf1_update_ref_count_w_inactive, .allowedTypes = EntryType::BOOL},
        {.tagId = TagId::sf1_speed_mult, .allowedTypes = EntryType::VAR_FLOAT},
        {.value = false, .tagId = TagId::sf1_speed_mult_is_dur, .allowedTypes = EntryType::BOOL},
        {.value = 0, .tagId = TagId::sf1_crop_start_frames, .allowedTypes = EntryType::INT},
        {.value = 0, .tagId = TagId::sf1_crop_end_frames, .allowedTypes = EntryType::INT},
        {.value = false, .tagId = TagId::sf1_rand_start_pt, .allowedTypes = EntryType::BOOL},
        {.value = false, .tagId = TagId::sf1_mirror, .allowedTypes = EntryType::BOOL},
        {.value = true, .tagId = TagId::sf1_proc_inactv_events, .allowedTypes = EntryType::BOOL},
        {.tagId = TagId::sf1_var_ctrl, .allowedTypes = EntryType::VAR_FLOAT},
        {.value = false, .tagId = TagId::sf1_sync_only_trans_out, .allowedTypes = EntryType::BOOL},
    };
}
