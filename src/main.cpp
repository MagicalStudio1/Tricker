#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>
#include "ui/EclipseMenu.hpp"
#include "config/ThemeManager.hpp"

using namespace geode::prelude;

$on_mod(Loaded) {
    log::info("Eclipse VIP Menu v1.10.2 loaded for Geometry Dash 2.2091");
    eclipse::ThemeManager::get().loadFromSettings();
    eclipse::ConfigStore::get().loadDefaults();
}

class $modify(EclipseMenuLayer, MenuLayer) {
    bool init() {
        if (!MenuLayer::init()) return false;
        eclipse::EclipseMenu::get().attachFloatingButton(this);
        return true;
    }
};
