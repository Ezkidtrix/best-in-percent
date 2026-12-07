#include <Geode/cocos/label_nodes/CCLabelBMFont.h>
#include <Geode/loader/SettingV3.hpp>
#include <Geode/Geode.hpp>
#include <Geode/utils/general.hpp>
#include <Geode/modify/PlayLayer.hpp>

using namespace geode::prelude;

struct Settings {
  bool enabled = true;
  bool practice = true;
};
static Settings settings;

class $modify(MyPlayLayer, PlayLayer) {
  void updateProgressbar() {
    PlayLayer::updateProgressbar();
    if (!settings.enabled || !m_level || !m_percentageLabel || m_isPlatformer || m_isEditor) return;

    std::string percent = m_percentageLabel->getString();
    if (!percent.empty() && percent.back() == '%') percent.pop_back();

    int best = m_level->getNormalPercent();
    if (m_isPracticeMode && settings.practice) best = m_level->m_practicePercent;

    m_percentageLabel->setString(fmt::format("{} / {}%", percent, best).c_str());
  }
};

$on_mod(Loaded) {
  listenForSettingChanges<bool>("enabled", [](bool val) {
    settings.enabled = val;
  });

  listenForSettingChanges<bool>("practice", [](bool val) {
    settings.practice = val;
  });
}