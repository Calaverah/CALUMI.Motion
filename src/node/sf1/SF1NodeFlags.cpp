#include "SF1NodeFlags.h"

namespace CALUMI::Motion
{
    SF1NodeFlagsEnum& SF1NodeFlagsEnum::instance()
    {
        static auto flags = new SF1NodeFlagsEnum();
        return *flags;
    }

    SF1NodeFlagsEnum* SF1NodeFlagsEnum::create(const QQmlEngine* qmlEngine, const QJSEngine* jsEngine)
    {
        Q_UNUSED(qmlEngine)
        Q_UNUSED(jsEngine)

        SF1NodeFlagsEnum* flags = &instance();
        QJSEngine::setObjectOwnership(flags, QJSEngine::CppOwnership);

        return flags;
    }


    QStringList SF1NodeFlagsEnum::flagList(bool localized)
    {
        static const QStringList list = {
            "Additive",
            "Adjust_1st_Person_FOV",
            "Allow_Rotation",
            "Animation_Driven",
            "Block_POV_Switch",
            "Blocking",
            "Cumulative_Rotation",
            "Disable_Foot_IK",
            "Disable_Interpolation",
            "Equip_Not_OK",
            "Force_Copy_Bone_Weights",
            "Force_Idle_Stop",
            "Full_Animation_No_Physics",
            "Graph_Supports_Strafe",
            "Is_Attack_Not_Ready",
            "Is_Busy",
            "Is_In_Flavor",
            "Is_Jumping",
            "Is_Reloading",
            "Is_Sprinting",
            "Is_Synced",
            "Manual_Graph_Change",
            "Motion_Driven",
            "No_IK",
            "Pathing_Interruptible_Idle",
            "Pipboy_Up",
            "Render_1st_Person_in_World",
            "Should_Pivot_to_Camera",
            "Speed_Synced",
            "Supported_Death_Anim",
            "Turn_Animation",
            "Want_Sprint",
            "Wants_Full_Ragdoll"
        };

        static constexpr std::array loc_list = {
            QT_TR_NOOP("Additive"),
            QT_TR_NOOP("Adjust 1st Person FOV"),
            QT_TR_NOOP("Allow Rotation"),
            QT_TR_NOOP("Animation Driven"),
            QT_TR_NOOP("Block POV Switch"),
            QT_TR_NOOP("Blocking"),
            QT_TR_NOOP("Cumulative Rotation"),
            QT_TR_NOOP("Disable Foot IK"),
            QT_TR_NOOP("Disable Interpolation"),
            QT_TR_NOOP("Equip Not OK"),
            QT_TR_NOOP("Force Copy Bone Weights"),
            QT_TR_NOOP("Force Idle Stop"),
            QT_TR_NOOP("Full Animation No Physics"),
            QT_TR_NOOP("Graph Supports Strafe"),
            QT_TR_NOOP("Is Attack Not Ready"),
            QT_TR_NOOP("Is Busy"),
            QT_TR_NOOP("Is In Flavor"),
            QT_TR_NOOP("Is Jumping"),
            QT_TR_NOOP("Is Reloading"),
            QT_TR_NOOP("Is Sprinting"),
            QT_TR_NOOP("Is Synced"),
            QT_TR_NOOP("Manual Graph Change"),
            QT_TR_NOOP("Motion Driven"),
            QT_TR_NOOP("No IK"),
            QT_TR_NOOP("Pathing Interruptible Idle"),
            QT_TR_NOOP("Pipboy Up"),
            QT_TR_NOOP("Render 1st Person in World"),
            QT_TR_NOOP("Should Pivot to Camera"),
            QT_TR_NOOP("Speed Synced"),
            QT_TR_NOOP("Supported Death Anim"),
            QT_TR_NOOP("Turn Animation"),
            QT_TR_NOOP("Want Sprint"),
            QT_TR_NOOP("Wants Full Ragdoll"),
        };

        if (!localized)
            return list;

        QStringList locOutput;
        locOutput.reserve(loc_list.size());

        for (const auto str : loc_list)
            locOutput.append(tr(str));

        return locOutput;
    }
}
