#include <Geode/Geode.hpp>
#include <Geode/modify/PauseLayer.hpp>
#include "../ui/EclipseMenu.hpp"

using namespace geode::prelude;

// Adds the Eclipse button to the pause menu so the menu is reachable in levels.
class $modify(EclipsePauseLayer, PauseLayer) {
    void customSetup() {
        PauseLayer::customSetup();
        eclipse::EclipseMenu::get().attachFloatingButton(this);
    }
};
