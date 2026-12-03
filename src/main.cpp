#include "Geode/cocos/label_nodes/CCLabelBMFont.h"
#include "Geode/loader/SettingV3.hpp"
#include <Geode/Geode.hpp>
#include <Geode/utils/general.hpp>
#include <Geode/modify/PlayLayer.hpp>

using namespace geode::prelude;

struct Settings {
  bool enabled = true;
  int decimals = 3;
};
static Settings settings;

class $modify(MyPlayLayer, PlayLayer) {
  void updateProgressbar() {
    PlayLayer::updateProgressbar();
    if (
      !settings.enabled || !settings.decimals || 
      !m_percentageLabel || !this->getCurrentPercent() ||
      m_isPlatformer || m_isEditor
    ) return;

    int decimal = std::pow(10, settings.decimals);
    int best = this->m_level->getNormalPercent();
    float percent = floor(this->getCurrentPercent() * decimal) / decimal;

    m_percentageLabel->setString(fmt::format("{} / {}%", percent, best).c_str());
  }
};

$on_mod(Loaded) {
  listenForSettingChanges<bool>("enabled", [](bool val) {
    settings.enabled = val;
  });

  listenForSettingChanges<int>("decimals", [](int val) {
    settings.decimals = val;
  });
}