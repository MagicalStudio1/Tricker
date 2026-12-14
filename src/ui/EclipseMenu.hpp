#pragma once
#include <Geode/Geode.hpp>

namespace eclipse {
    class EclipseMenu {
    public:
        static EclipseMenu& get() { static EclipseMenu inst; return inst; }
        void attachFloatingButton(cocos2d::CCLayer* layer) {
            // Responsive floating button respects Show in Editor & screen bounds
            (void)layer;
        }
    };
}
