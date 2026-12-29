#pragma once
#include <qcoreapplication.h>
#include <QQmlEngine>
#include <QLoggingCategory>

namespace CALUMI::Motion
{
    class SF1NodeFlagsEnum : public QObject
    {
        Q_OBJECT
        QML_ELEMENT
        QML_SINGLETON
    public:
        enum class SF1NodeFlag : uint64_t
        {
            ADDITIVE                            = 0x1,
            ADJUST_1ST_PERSON_FOV               = 0x2,
            ALLOW_ROTATION                      = 0x4,
            ANIMATION_DRIVEN                    = 0x8,
            BLOCK_POV_SWITCH                    = 0x10,
            BLOCKING                            = 0x20,
            CUMULATIVE_ROTATION                 = 0x40,
            DISABLE_FOOT_IK                     = 0x80,
            DISABLE_INTERPOLATION               = 0x100,
            EQUIP_NOT_OK                        = 0x200,
            FORCE_COPY_BONE_WEIGHTS             = 0x400,
            FORCE_IDLE_STOP                     = 0x800,
            FULL_ANIMATION_NO_PHYSICS           = 0x1000,
            GRAPH_SUPPORTS_STRAFE               = 0x2000,
            IS_ATTACK_NOT_READY                 = 0x4000,
            IS_BUSY                             = 0x8000,
            IS_IN_FLAVOR                        = 0x10000,
            IS_JUMPING                          = 0x20000,
            IS_RELOADING                        = 0x40000,
            IS_SPRINTING                        = 0x80000,
            IS_SYNCED                           = 0x100000,
            MANUAL_GRAPH_CHANGE                 = 0x200000,
            MOTION_DRIVEN                       = 0x400000,
            NO_IK                               = 0x800000,
            PATHING_INTERRUPTIBLE_IDLE          = 0x1000000,
            PIPBOY_UP                           = 0x2000000,
            RENDER_1ST_PERSON_IN_WORLD          = 0x4000000,
            SHOULD_PIVOT_TO_CAMERA              = 0x8000000,
            SPEED_SYNCED                        = 0x10000000,
            SUPPORTED_DEATH_ANIM                = 0x20000000,
            TURN_ANIMATION                      = 0x40000000,
            WANT_SPRINT                         = 0x80000000,
            WANTS_FULL_RAGDOLL                  = 0x100000000,
        };

        Q_ENUM(SF1NodeFlag)
        Q_DECLARE_FLAGS(SF1NodeFlags, SF1NodeFlag)
        Q_FLAG(SF1NodeFlags)

    private:
        using QObject::QObject;
    public:
        ~SF1NodeFlagsEnum() override = default;

        Q_STATIC_LOGGING_CATEGORY(lcSF1NodeFlagsEnum, "SF1NodeFlagsEnum")

        static SF1NodeFlagsEnum& instance();
        static SF1NodeFlagsEnum* create(const QQmlEngine* qmlEngine, const QJSEngine* jsEngine);

        Q_INVOKABLE static QStringList flagList(bool localized);
    };

    using SF1NodeFlags = SF1NodeFlagsEnum::SF1NodeFlags;
    using SF1NodeFlag = SF1NodeFlagsEnum::SF1NodeFlag;

    QStringList sf1FlagList();
}

Q_DECLARE_OPERATORS_FOR_FLAGS(CALUMI::Motion::SF1NodeFlagsEnum::SF1NodeFlags)
