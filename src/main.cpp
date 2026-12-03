#include <Geode/Geode.hpp>
#include <Geode/modify/PauseLayer.hpp>

using namespace geode::prelude;

class AxionPopup : public Popup {
protected:
    bool init() {
        if (!Popup::init(340.f, 250.f))
            return false;

        this->setTitle("AXION / MACRO");

        auto size = m_mainLayer->getContentSize();

        // Центрируем меню относительно окна
        auto menu = CCMenu::create();
        menu->setPosition({
            size.width / 2.f,
            size.height / 2.f
        });
        m_mainLayer->addChild(menu);

        auto addButton = [&](char const* name, float x, float y) {
            auto sprite = ButtonSprite::create(name);
            auto button = CCMenuItemSpriteExtra::create(
                sprite,
                this,
                menu_selector(AxionPopup::onComingSoon)
            );

            button->setScale(0.65f);
            button->setPosition({x, y});
            menu->addChild(button);
        };

        // Заголовки колонок
        auto macroLabel = CCLabelBMFont::create(
            "MACRO CONTROLS", "bigFont.fnt"
        );
        macroLabel->setScale(0.32f);
        macroLabel->setPosition({-80.f, 65.f});
        menu->addChild(macroLabel);

        auto settingsLabel = CCLabelBMFont::create(
            "SETTINGS", "bigFont.fnt"
        );
        settingsLabel->setScale(0.32f);
        settingsLabel->setPosition({80.f, 65.f});
        menu->addChild(settingsLabel);

        // Левая колонка
        addButton("Record", -80.f, 25.f);
        addButton("Stop",   -80.f, -20.f);
        addButton("Play",   -80.f, -65.f);

        // Правая колонка
        addButton("Save", 80.f, 25.f);
        addButton("Load", 80.f, -20.f);
        addButton("Edit", 80.f, -65.f);

        // Дополнительные настройки
        addButton("TPS Bypass", 80.f, -105.f);
        addButton("Speedhack", 80.f, -140.f);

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

class $modify(AxionPauseLayer, PauseLayer) {
    void customSetup() {
        PauseLayer::customSetup();

        auto winSize = CCDirector::sharedDirector()->getWinSize();

        auto menu = CCMenu::create();
        menu->setPosition({0.f, 0.f});

        auto sprite = ButtonSprite::create("AXION");

        auto button = CCMenuItemSpriteExtra::create(
            sprite,
            this,
            menu_selector(AxionPauseLayer::onAxion)
        );

        button->setPosition({
            winSize.width / 2.f,
            42.f
        });

        menu->addChild(button);
        this->addChild(menu, 1000);
    }

    void onAxion(CCObject*) {
        auto popup = AxionPopup::create();

        if (popup)
            popup->show();
    }
};
