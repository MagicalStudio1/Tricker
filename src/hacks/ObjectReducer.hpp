#pragma once
#include <Geode/Geode.hpp>
#include "../config/ThemeManager.hpp"

// "Reduce Objects": in levels with many objects, decoration objects (which have
// no collision and no effect on gameplay) are never made visible, so the game
// draws far fewer sprites. Gameplay objects (blocks, spikes, portals, orbs,
// triggers, ...) are never touched.
namespace eclipse::reducer {
    struct State {
        bool active = false;   // feature on AND level is big enough
        int strength = 1;      // 1 = high-detail decorations only, 2 = all decorations
    };
    inline State& state() { static State s; return s; }

    // Re-evaluated every frame from PlayLayer so toggling in the pause menu applies live.
    inline void refresh(PlayLayer* pl) {
        auto& cfg = ConfigStore::get();
        auto& st = state();
        if (!pl || !cfg.getBool("reduceObjects", false)) { st.active = false; return; }
        int count = pl->m_objects ? static_cast<int>(pl->m_objects->count()) : 0;
        st.active = count >= cfg.getInt("reduceObjectsThreshold", 10000);
        st.strength = cfg.getInt("reduceObjectsLevel", 1);
    }

    inline bool shouldHide(GameObject* obj) {
        auto& st = state();
        if (!st.active || !PlayLayer::get()) return false;
        if (obj->m_objectType != GameObjectType::Decoration) return false;
        return st.strength >= 2 || obj->m_isHighDetail;
    }
}
