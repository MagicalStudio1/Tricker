#include "EclipseMenu.hpp"

using namespace geode::prelude;

namespace {
    struct Toggle { const char* id; const char* label; };
    const Toggle kToggles[] = {
        {"noclip", "Noclip"},
        {"show-hitboxes", "Show Hitboxes"},
        {"show-trajectory", "Show Trajectory"},
        {"solid-wave-trail", "Solid Wave Trail"},
        {"wave-trail-pulse", "Wave Pulse"},
        {"startpos-switcher", "StartPos Switcher"},
        {"no-short-numbers", "No Short Numbers"},
        {"show-total-attempts", "Total Attempts"},
        {"auto-safe-mode", "Auto Safe Mode"},
        {"safe-mode", "Safe Mode"},
        {"icon-bypass", "Icon Bypass"},
        {"copy-hack", "Copy Hack"},
        {"jump-hack", "Jump Hack"},
        {"accurate-percentage", "Accurate %"},
    };
    constexpr int kMenuTag = 0xEC11;
}

class EclipseMenuLayer : public CCLayerColor {
protected:
    CCLabelBMFont* m_speedLabel = nullptr;

    bool init() override {
        if (!CCLayerColor::init()) return false;
        this->setColor({0, 0, 0});
        this->setOpacity(150);
        this->setTag(kMenuTag);
        this->setTouchEnabled(true);
        this->setTouchMode(kCCTouchesOneByOne);
        this->setTouchPriority(-500);
        this->setKeypadEnabled(true);

        auto win = CCDirector::get()->getWinSize();

        auto bg = CCScale9Sprite::create("GJ_square01.png");
        bg->setContentSize({400.f, 270.f});
        bg->setPosition(win / 2);
        this->addChild(bg);

        auto title = CCLabelBMFont::create("Eclipse VIP Menu", "goldFont.fnt");
        title->setScale(0.8f);
        title->setPosition(win.width / 2, win.height / 2 + 120.f);
        this->addChild(title);

        auto menu = CCMenu::create();
        menu->setPosition(0, 0);
        menu->setTouchPriority(-501);
        this->addChild(menu);

        auto mod = Mod::get();
        float left = win.width / 2 - 185.f;
        float top = win.height / 2 + 88.f;
        for (int i = 0; i < static_cast<int>(std::size(kToggles)); i++) {
            int col = i % 2, row = i / 2;
            float x = left + col * 195.f;
            float y = top - row * 30.f;
            auto t = CCMenuItemToggler::createWithStandardSprites(
                this, menu_selector(EclipseMenuLayer::onToggle), 0.55f);
            t->setTag(i);
            t->toggle(mod->getSettingValue<bool>(kToggles[i].id));
            t->setPosition(x + 14.f, y);
            menu->addChild(t);

            auto label = CCLabelBMFont::create(kToggles[i].label, "bigFont.fnt");
            label->setScale(0.42f);
            label->setAnchorPoint({0.f, 0.5f});
            label->setPosition(x + 34.f, y);
            this->addChild(label);
        }

        // Speedhack - / +
        float sy = win.height / 2 - 128.f + 28.f;
        auto minus = CCMenuItemSpriteExtra::create(
            ButtonSprite::create("-", 30, true, "bigFont.fnt", "GJ_button_04.png", 30.f, 0.6f),
            this, menu_selector(EclipseMenuLayer::onSpeedDown));
        minus->setPosition(win.width / 2 - 110.f, sy);
        menu->addChild(minus);
        auto plus = CCMenuItemSpriteExtra::create(
            ButtonSprite::create("+", 30, true, "bigFont.fnt", "GJ_button_04.png", 30.f, 0.6f),
            this, menu_selector(EclipseMenuLayer::onSpeedUp));
        plus->setPosition(win.width / 2 + 110.f, sy);
        menu->addChild(plus);
        m_speedLabel = CCLabelBMFont::create("", "bigFont.fnt");
        m_speedLabel->setScale(0.5f);
        m_speedLabel->setPosition(win.width / 2, sy);
        this->addChild(m_speedLabel);
        this->refreshSpeed();

        auto close = CCMenuItemSpriteExtra::create(
            CCSprite::createWithSpriteFrameName("GJ_closeBtn_001.png"),
            this, menu_selector(EclipseMenuLayer::onClose));
        close->setPosition(win.width / 2 + 200.f - 12.f, win.height / 2 + 135.f - 12.f);
        menu->addChild(close);
        return true;
    }

    void refreshSpeed() {
        m_speedLabel->setString(fmt::format("Speed: {:.2f}x",
            Mod::get()->getSettingValue<double>("speedhack")).c_str());
    }
    void addSpeed(double d) {
        auto mod = Mod::get();
        double v = std::clamp(mod->getSettingValue<double>("speedhack") + d, 0.05, 10.0);
        mod->setSettingValue<double>("speedhack", std::round(v * 100.0) / 100.0);
        this->refreshSpeed();
    }
    void onSpeedDown(CCObject*) { addSpeed(-0.1); }
    void onSpeedUp(CCObject*) { addSpeed(0.1); }

    void onToggle(CCObject* sender) {
        auto t = static_cast<CCMenuItemToggler*>(sender);
        // The toggler reports its state from before the tap.
        Mod::get()->setSettingValue<bool>(kToggles[t->getTag()].id, !t->isToggled());
    }
    void onClose(CCObject*) { this->removeFromParentAndCleanup(true); }
    void keyBackClicked() override { this->onClose(nullptr); }
    bool ccTouchBegan(CCTouch*, CCEvent*) override { return true; }

public:
    static EclipseMenuLayer* create() {
        auto ret = new EclipseMenuLayer();
        if (ret->init()) { ret->autorelease(); return ret; }
        delete ret;
        return nullptr;
    }
};

namespace eclipse {
    void EclipseMenu::open() {
        auto scene = CCDirector::get()->getRunningScene();
        if (!scene || scene->getChildByTag(kMenuTag)) return;
        if (auto layer = EclipseMenuLayer::create()) scene->addChild(layer, 10000);
    }

    void EclipseMenu::attachFloatingButton(CCLayer* layer) {
        auto menu = CCMenu::create();
        auto btn = CCMenuItemExt::createSpriteExtra(
            ButtonSprite::create("Eclipse", 60, true, "bigFont.fnt", "GJ_button_01.png", 28.f, 0.6f),
            [](CCObject*) { EclipseMenu::get().open(); });
        menu->addChild(btn);
        auto win = CCDirector::get()->getWinSize();
        menu->setPosition(48.f, win.height - 24.f);
        layer->addChild(menu, 100);
    }
}
