
#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>

using namespace geode::prelude;

class AxionPopup : public Popup {
protected:
    bool init() {
        if (!Popup::init(340.f, 250.f))
            return false;

        this->setTitle("AXION  /  MACRO");

        auto menu = CCMenu::create();
        menu->setPosition({0.f, 0.f});
        m_mainLayer->addChild(menu);

        // Macro controls
        auto addButton = [&](char const* name, float x, float y) {
            auto sprite = ButtonSprite::create(name);
            auto button = CCMenuItemSpriteExtra::create(
                sprite, this,
                menu_selector(AxionPopup::onComingSoon)
            );

            button->setPosition({x, y});
            menu->addChild(button);
        };

        addButton("Record", -85.f, 65.f);
        addButton("Stop",  -85.f, 25.f);
        addButton("Play",  -85.f, -15.f);

        addButton("Save",   65.f, 65.f);
        addButton("Load",   65.f, 25.f);
        addButton("Edit",   65.f, -15.f);

        // Section labels
        auto macroLabel = CCLabelBMFont::create(
            "MACRO CONTROLS", "bigFont.fnt"
        );
        macroLabel->setScale(0.38f);
        macroLabel->setPosition({-85.f, 100.f});
        m_mainLayer->addChild(macroLabel);

        auto settingsLabel = CCLabelBMFont::create(
            "SETTINGS", "bigFont.fnt"
        );
        settingsLabel->setScale(0.38f);
        settingsLabel->setPosition({65.f, 100.f});
        m_mainLayer->addChild(settingsLabel);

        // Settings buttons
        addButton("TPS Bypass", 65.f, -65.f);
        addButton("Speedhack", 65.f, -100.f);

        auto info = CCLabelBMFont::create(
            "More settings coming soon",
            "chatFont.fnt"
        );
        info->setScale(0.55f);
        info->setPosition({0.f, -145.f});
        m_mainLayer->addChild(info);

        return true;
    }

    void onComingSoon(CCObject*) {
        FLAlertLayer::create(
            "Axion",
            "This feature is not implemented yet.",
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

class $modify(AxionPlayLayer, PlayLayer) {
    bool init(
        GJGameLevel* level,
        bool useReplay,
        bool dontCreateObjects
    ) {
        if (!PlayLayer::init(level, useReplay, dontCreateObjects))
            return false;

        auto winSize = CCDirector::sharedDirector()->getWinSize();

        // Bottom-center Axion button
        auto menu = CCMenu::create();
        menu->setPosition({0.f, 0.f});

        auto sprite = ButtonSprite::create("AXION");
        auto button = CCMenuItemSpriteExtra::create(
            sprite,
            this,
            menu_selector(AxionPlayLayer::onAxion)
        );

        button->setPosition({
            winSize.width / 2.f,
            42.f
        });

        menu->addChild(button);
        this->addChild(menu, 1000);

        return true;
    }

    void onAxion(CCObject*) {
        auto popup = AxionPopup::create();
        if (popup)
            popup->show();
    }
};
