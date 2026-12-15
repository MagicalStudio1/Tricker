#pragma once
#include <Geode/Geode.hpp>

namespace eclipse {
    class EclipseMenu {
    public:
        static EclipseMenu& get() { static EclipseMenu inst; return inst; }
        // Adds the floating "Eclipse" button to a layer; tapping it opens the menu.
        void attachFloatingButton(cocos2d::CCLayer* layer);
        // Opens the hack menu on the running scene.
        void open();
    };
}
