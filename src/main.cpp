
#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>

using namespace geode::prelude;

class AxionPopup : public Popup {
protected:
    bool init() {
        if (!Popup::init(260.f, 190.f))
            return false;

        this->setTitle("Axion Macro");

        auto menu = CCMenu::create();
        menu->setPosition({0.f, 0.f});
        m_mainLayer->addChild(menu);

        auto addButton = [&](char const* name, float y) {
            auto sprite = ButtonSprite::create(name);
            auto button = CCMenuItemSpriteExtra::create(
                sprite, this, menu_selector(AxionPopup::onComingSoon)
            );
            button->setPosition({0.f, y});
            menu->addChild(button);
        };

        addButton("Record", 48.f);
        addButton("Stop", 20.f);
        addButton("Play", -8.f);
        addButton("Save", -36.f);
        addButton("Load", -64.f);

        return true;
    }

    void onComingSoon(CCObject*) {
        FLAlertLayer::create(
            "Axion",
            "This feature is coming soon!",
            "OK"
        )->show();
    }

public:
    static AxionPopup* create() {
        auto ret = new AxionPopup();

        if (ret->init()) {
            ret->autorelease();
            return ret;
        }

        delete ret;
        return nullptr;
    }
};

class $modify(AxionMenuLayer, MenuLayer) {
    void onAxion(CCObject*) {
        AxionPopup::create()->show();
    }

    bool init() {
        if (!MenuLayer::init())
            return false;

        auto winSize = CCDirector::sharedDirector()->getWinSize();

        auto menu = CCMenu::create();
        menu->setPosition({winSize.width - 65.f, 75.f});

        auto sprite = ButtonSprite::create("Axion");
        auto button = CCMenuItemSpriteExtra::create(
            sprite, this, menu_selector(AxionMenuLayer::onAxion)
        );

        menu->addChild(button);
        this->addChild(menu);

        return true;
    }
};
