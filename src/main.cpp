#include "Geode/cocos/label_nodes/CCLabelBMFont.h"
#include "Geode/loader/SettingV3.hpp"
#include "Geode/utils/general.hpp"
#include <Geode/Geode.hpp>
#include <Geode/utils/general.hpp>
#include <Geode/modify/PlayLayer.hpp>

using namespace geode::prelude;

struct Settings {
  bool enabled = true;
};
static Settings settings;

class $modify(MyPlayLayer, PlayLayer) {
  void postUpdate(float dt) {
    PlayLayer::postUpdate(dt);
    if (!settings.enabled || m_percentageLabel || m_isPlatformer || m_isEditor) return;

    int best = this->m_level->getNormalPercent();
    float percent = utils::numFromString<float>(std::string_view(m_percentageLabel->getString())).unwrapOrDefault();

    m_percentageLabel->setString(fmt::format("{} / {}%", percent, best).c_str());
  }
};

$on_mod(Loaded) {
  listenForSettingChanges<bool>("enabled", [](bool val) -> {
    settings.enabled = val;
  });
}