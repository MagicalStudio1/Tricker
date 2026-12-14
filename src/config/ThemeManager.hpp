#pragma once
#include <string>
#include <unordered_map>

namespace eclipse {
    class ConfigStore {
    public:
        static ConfigStore& get() { static ConfigStore inst; return inst; }
        void loadDefaults() {
            m_bools["noclip"] = false;
            m_bools["showHitboxes"] = true;
            m_bools["showTrajectory"] = true;
            m_bools["solidWaveTrail"] = true;
            m_bools["startposSwitcher"] = true;
            m_bools["noShortNumbers"] = false;
            m_bools["showTotalAttempts"] = true;
            m_bools["autoSafeMode"] = true;
            m_bools["iconBypass"] = true;
            m_bools["copyHack"] = true;
            m_floats["speedhack"] = 1.00f;
            m_ints["noclipDeathLimit"] = 0;
        }
        bool getBool(const std::string& k, bool fb) const {
            auto it = m_bools.find(k); return it != m_bools.end() ? it->second : fb;
        }
        int getInt(const std::string& k, int fb) const {
            auto it = m_ints.find(k); return it != m_ints.end() ? it->second : fb;
        }
        float getFloat(const std::string& k, float fb) const {
            auto it = m_floats.find(k); return it != m_floats.end() ? it->second : fb;
        }
    private:
        std::unordered_map<std::string, bool> m_bools;
        std::unordered_map<std::string, int> m_ints;
        std::unordered_map<std::string, float> m_floats;
    };

    class ThemeManager {
    public:
        static ThemeManager& get() { static ThemeManager inst; return inst; }
        std::string activeTheme = "obsidian";
        std::string uiMode = "imgui-tabbed";
        void loadFromSettings() {}
    };
}
