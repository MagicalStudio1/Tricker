#include <Geode/Geode.hpp>
#include <Geode/modify/HardStreak.hpp>
#include "../config/ThemeManager.hpp"

using namespace geode::prelude;

class $modify(EclipseWaveTrail, HardStreak) {
    void updateStroke(float dt) {
        auto& cfg = eclipse::ConfigStore::get();
        if (cfg.getBool("solidWaveTrail", true)) {
            this->setBlendFunc({GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA});
            this->setOpacity(255);
        }
        if (cfg.getBool("waveTrailPulse", false)) {
            this->setScale(1.0f + std::sin(dt * 18.f) * 0.12f);
        }
        HardStreak::updateStroke(dt);
    }
};
