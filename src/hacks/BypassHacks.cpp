#include <Geode/Geode.hpp>
#include <Geode/modify/GameManager.hpp>
#include <Geode/modify/LevelInfoLayer.hpp>
#include "../config/ThemeManager.hpp"

using namespace geode::prelude;

class $modify(EclipseGameManager, GameManager) {
    bool isIconUnlocked(int id, IconType type) {
        if (eclipse::ConfigStore::get().getBool("iconBypass", true)) return true;
        return GameManager::isIconUnlocked(id, type);
    }
    bool isColorUnlocked(int id, UnlockType type) {
        if (eclipse::ConfigStore::get().getBool("iconBypass", true)) return true;
        return GameManager::isColorUnlocked(id, type);
    }
};

class $modify(EclipseLevelInfo, LevelInfoLayer) {
    bool init(GJGameLevel* level, bool challenge) {
        if (!LevelInfoLayer::init(level, challenge)) return false;
        if (level && eclipse::ConfigStore::get().getBool("copyHack", true)) {
            level->m_password = 1; // Copy unlocked without password
        }
        return true;
    }
};
