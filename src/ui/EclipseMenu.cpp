#include "EclipseMenu.hpp"

using namespace geode::prelude;

namespace {
    struct Toggle { const char* id; const char* label; int cat; };
    const char* kCats[] = {"Core", "Cosmetic", "Level", "Bypass"};
    const Toggle kToggles[] = {
        {"noclip", "Noclip", 0},
        {"safe-mode", "Safe Mode", 0},
        {"auto-safe-mode", "Auto Safe Mode", 0},
        {"jump-hack", "Jump Hack", 0},
        {"solid-wave-trail", "Solid Wave Trail", 1},
        {"wave-trail-pulse", "Wave Pulse", 1},
        {"hide-attempts", "Hide Attempts", 1},
        {"hide-player", "Hide Player", 1},
        {"cheat-indicator", "Cheat Indicator", 1},
        {"show-hitboxes", "Show Hitboxes", 1},
        {"show-trajectory", "Show Trajectory", 1},
        {"no-short-numbers", "No Short Numbers", 1},
        {"show-total-attempts", "Total Attempts", 1},
        {"accurate-percentage", "Accurate %", 2},
        {"auto-practice", "Auto Practice Mode", 2},
        {"startpos-switcher", "StartPos Switcher", 2},
        {"icon-bypass", "Icon Bypass", 3},
        {"copy-hack", "Copy Hack", 3},
    };
    constexpr int kMenuTag = 0xEC11;
}

class EclipseMenuLayer : public CCLayerColor {
protected:
    CCLabelBMFont* m_speedLabel = nullptr;
    CCNode* m_content = nullptr;
    CCMenu* m_tabMenu = nullptr;
    int m_cat = 0;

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
        bg->setContentSize({440.f, 270.f});
        bg->setPosition(win / 2);
        this->addChild(bg);

        auto title = CCLabelBMFont::create("Eclipse VIP Menu", "goldFont.fnt");
        title->setScale(0.8f);
        title->setPosition(win.width / 2, win.height / 2 + 120.f);
        this->addChild(title);

        m_tabMenu = CCMenu::create();
        m_tabMenu->setPosition(0, 0);
        m_tabMenu->setTouchPriority(-501);
        this->addChild(m_tabMenu);

        for (int i = 0; i < static_cast<int>(std::size(kCats)); i++) {
            auto tab = CCMenuItemSpriteExtra::create(
                ButtonSprite::create(kCats[i], 70, true, "bigFont.fnt", "GJ_button_04.png", 24.f, 0.5f),
                this, menu_selector(EclipseMenuLayer::onTab));
            tab->setTag(i);
            tab->setPosition(win.width / 2 - 165.f, win.height / 2 + 80.f - i * 34.f);
            m_tabMenu->addChild(tab);
        }

        auto close = CCMenuItemSpriteExtra::create(
            CCSprite::createWithSpriteFrameName("GJ_closeBtn_001.png"),
            this, menu_selector(EclipseMenuLayer::onClose));
        close->setPosition(win.width / 2 + 220.f - 12.f, win.height / 2 + 135.f - 12.f);
        m_tabMenu->addChild(close);

        this->buildPage();
        return true;
    }

    void buildPage() {
        if (m_content) m_content->removeFromParentAndCleanup(true);
        m_speedLabel = nullptr;
        m_content = CCNode::create();
        this->addChild(m_content);

        auto win = CCDirector::get()->getWinSize();
        auto menu = CCMenu::create();
        menu->setPosition(0, 0);
        menu->setTouchPriority(-501);
        m_content->addChild(menu);

        auto mod = Mod::get();
        float left = win.width / 2 - 100.f;
        float top = win.height / 2 + 80.f;
        int n = 0;
        for (int i = 0; i < static_cast<int>(std::size(kToggles)); i++) {
            if (kToggles[i].cat != m_cat) continue;
            int col = n % 2, row = n / 2;
            n++;
            float x = left + col * 150.f;
            float y = top - row * 30.f;
            auto t = CCMenuItemToggler::createWithStandardSprites(
                this, menu_selector(EclipseMenuLayer::onToggle), 0.55f);
            t->setTag(i);
            t->toggle(mod->getSettingValue<bool>(kToggles[i].id));
            t->setPosition(x, y);
            menu->addChild(t);

            auto label = CCLabelBMFont::create(kToggles[i].label, "bigFont.fnt");
            label->setScale(0.36f);
            label->setAnchorPoint({0.f, 0.5f});
            label->setPosition(x + 20.f, y);
            m_content->addChild(label);
        }

        if (m_cat == 0) {
            float sy = win.height / 2 - 70.f;
            auto minus = CCMenuItemSpriteExtra::create(
                ButtonSprite::create("-", 30, true, "bigFont.fnt", "GJ_button_04.png", 30.f, 0.6f),
                this, menu_selector(EclipseMenuLayer::onSpeedDown));
            minus->setPosition(win.width / 2 - 60.f, sy);
            menu->addChild(minus);
            auto plus = CCMenuItemSpriteExtra::create(
                ButtonSprite::create("+", 30, true, "bigFont.fnt", "GJ_button_04.png", 30.f, 0.6f),
                this, menu_selector(EclipseMenuLayer::onSpeedUp));
            plus->setPosition(win.width / 2 + 160.f, sy);
            menu->addChild(plus);
            m_speedLabel = CCLabelBMFont::create("", "bigFont.fnt");
            m_speedLabel->setScale(0.5f);
            m_speedLabel->setPosition(win.width / 2 + 50.f, sy);
            m_content->addChild(m_speedLabel);
            this->refreshSpeed();
        }
    }

    void refreshSpeed() {
        if (!m_speedLabel) return;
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

    void onTab(CCObject* sender) {
        m_cat = static_cast<CCNode*>(sender)->getTag();
        this->buildPage();
    }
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
