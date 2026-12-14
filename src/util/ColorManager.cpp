#include "ColorManager.h"

#include <numbers>
#include <QRandomGenerator>

namespace CALUMI::Motion
{
    ColorManager& ColorManager::instance()
    {
        static auto colors = new ColorManager();
        return *colors;
    }

    ColorManager* ColorManager::create(const QQmlEngine* qmlEngine, const QJSEngine* jsEngine)
    {
        Q_UNUSED(qmlEngine)
        Q_UNUSED(jsEngine)

        ColorManager* colors = &instance();
        QJSEngine::setObjectOwnership(colors, QJSEngine::CppOwnership);

        return colors;
    }

    QColor ColorManager::generateBrightColor()
    {
        auto *rng = QRandomGenerator::global();

        auto hue = rng->generateDouble();
        constexpr auto sat = 0.80;
        constexpr auto lgt = 0.65;
        constexpr auto goldenRatioConj = std::numbers::phi - 1.0;

        hue = std::fmod(hue + goldenRatioConj, 1.0f);

        return QColor::fromHslF(static_cast<float>(hue), sat, lgt);
    }
}
