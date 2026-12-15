#pragma once
#include <string>
#include <Geode/Geode.hpp>

namespace eclipse {
    // Reads values from the mod's Geode settings (mod.json). Keys are camelCase
    // in code and kebab-case in settings, e.g. "showHitboxes" -> "show-hitboxes".
    class ConfigStore {
    public:
        static ConfigStore& get() { static ConfigStore inst; return inst; }
        void loadDefaults() {}
        bool getBool(const std::string& k, bool fb) const {
            auto id = toId(k);
            auto mod = geode::Mod::get();
            return mod->hasSetting(id) ? mod->getSettingValue<bool>(id) : fb;
        }
        int getInt(const std::string& k, int fb) const {
            auto id = toId(k);
            auto mod = geode::Mod::get();
            return mod->hasSetting(id) ? static_cast<int>(mod->getSettingValue<int64_t>(id)) : fb;
        }
        float getFloat(const std::string& k, float fb) const {
            auto id = toId(k);
            auto mod = geode::Mod::get();
            return mod->hasSetting(id) ? static_cast<float>(mod->getSettingValue<double>(id)) : fb;
        }
    private:
        static std::string toId(const std::string& k) {
            std::string out;
            for (char c : k) {
                if (c >= 'A' && c <= 'Z') { out += '-'; out += static_cast<char>(c - 'A' + 'a'); }
                else out += c;
            }
            return out;
        }
    };

    class ThemeManager {
    public:
        static ThemeManager& get() { static ThemeManager inst; return inst; }
        std::string activeTheme = "obsidian";
        std::string uiMode = "imgui-tabbed";
        void loadFromSettings() {
            auto mod = geode::Mod::get();
            activeTheme = mod->getSettingValue<std::string>("theme");
            uiMode = mod->getSettingValue<std::string>("ui-mode");
        }
    };
}
