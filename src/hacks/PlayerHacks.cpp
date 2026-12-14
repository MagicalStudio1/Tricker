#include <Geode/Geode.hpp>
#include <Geode/modify/PlayerObject.hpp>
#include <Geode/modify/CCScheduler.hpp>
#include "../config/ThemeManager.hpp"

using namespace geode::prelude;

class $modify(EclipseScheduler, CCScheduler) {
    void update(float dt) {
        float speed = eclipse::ConfigStore::get().getFloat("speedhack", 1.00f);
        if (speed <= 0.01f) speed = 1.0f;
        CCScheduler::update(dt * speed);
    }
};

class $modify(EclipsePlayer, PlayerObject) {
    void pushButton(PlayerButton btn) {
        auto& cfg = eclipse::ConfigStore::get();
        if (cfg.getBool("jumpHack", false)) {
            m_isOnGround = true;
        }
        PlayerObject::pushButton(btn);
    }
};
