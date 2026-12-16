#include <Geode/Geode.hpp>
#include <cmath>
#include <Geode/modify/PlayLayer.hpp>
#include <Geode/modify/GJBaseGameLayer.hpp>
#include "../config/ThemeManager.hpp"
#include "ObjectReducer.hpp"

using namespace geode::prelude;

class $modify(EclipsePlayLayer, PlayLayer) {
    struct Fields {
        int noclipDeaths = 0;
        int totalFrames = 0;
        int deathFrames = 0;
        size_t startPosIndex = 0;
        bool safeModeTriggered = false;
    };

    void destroyPlayer(PlayerObject* player, GameObject* obj) {
        auto& cfg = eclipse::ConfigStore::get();
        if (cfg.getBool("noclip", false)) {
            m_fields->noclipDeaths++;
            m_fields->deathFrames++;
            if (m_fields->noclipDeaths > 0 && cfg.getBool("autoSafeMode", true)) {
                m_fields->safeModeTriggered = true;
            }
            int limit = cfg.getInt("noclipDeathLimit", 0);
            if (limit > 0 && m_fields->noclipDeaths >= limit) {
                resetLevel();
                return;
            }
            return;
        }
        PlayLayer::destroyPlayer(player, obj);
    }

    void setupHasCompleted() {
        PlayLayer::setupHasCompleted();
        if (eclipse::ConfigStore::get().getBool("autoPractice", false)) {
            this->togglePracticeMode(true);
        }
    }

    void postUpdate(float dt) {
        PlayLayer::postUpdate(dt);
        eclipse::reducer::refresh(this);
        auto& c = eclipse::ConfigStore::get();
        if (m_attemptLabel) m_attemptLabel->setVisible(!c.getBool("hideAttempts", false));
        if (m_player1) m_player1->setVisible(!c.getBool("hidePlayer", false));
        if (m_player2) m_player2->setVisible(!c.getBool("hidePlayer", false));
        this->updateCheatIndicator();
        if (eclipse::ConfigStore::get().getBool("showHitboxes", true)) {
            m_isDebugDrawEnabled = true;
            this->updateDebugDraw();
        }
    }

    void updateCheatIndicator() {
        constexpr int kDotTag = 0xC4EA7;
        auto& c = eclipse::ConfigStore::get();
        auto dot = static_cast<CCLabelBMFont*>(this->getChildByTag(kDotTag));
        if (!c.getBool("cheatIndicator", true)) {
            if (dot) dot->setVisible(false);
            return;
        }
        if (!dot) {
            dot = CCLabelBMFont::create(".", "bigFont.fnt");
            dot->setTag(kDotTag);
            dot->setScale(1.2f);
            dot->setPosition(8.f, CCDirector::get()->getWinSize().height - 8.f);
            this->addChild(dot, 1000);
        }
        dot->setVisible(true);
        bool cheating = c.getBool("noclip", false) || c.getBool("jumpHack", false)
            || std::abs(c.getFloat("speedhack", 1.f) - 1.f) > 0.001f
            || c.getBool("safeMode", false);
        dot->setColor(cheating ? ccColor3B{255, 60, 60} : ccColor3B{60, 255, 60});
    }

    void updateProgressbar() {
        PlayLayer::updateProgressbar();
        if (!eclipse::ConfigStore::get().getBool("accuratePercentage", true)) return;
        float percent = std::floor(this->getCurrentPercent() * 100.f) / 100.f;
        if (m_percentageLabel) {
            m_percentageLabel->setString(fmt::format("{:.2f}%", percent).c_str());
        }
    }

    void levelComplete() {
        auto& cfg = eclipse::ConfigStore::get();
        if (m_fields->safeModeTriggered || cfg.getBool("safeMode", false)) {
            log::info("[Eclipse] Safe Mode blocked level completion save.");
            return;
        }
        PlayLayer::levelComplete();
    }
};
