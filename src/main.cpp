#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>

using namespace geode::prelude;

// Главное окно Axion
class AxionPopup : public Popup {
protected:
    bool init() {
        if (!Popup::init(370.f, 250.f))
            return false;

        this->setTitle("AXION CONTROL");

        auto menu = CCMenu::create();
        menu->setPosition({0.f, 0.f});
        m_mainLayer->addChild(menu);

        // Заголовки секций
        auto macroTitle = CCLabelBMFont::create(
            "MACRO DECK", "bigFont.fnt"
        );
        macroTitle->setScale(0.42f);
        macroTitle->setPosition({-92.f, 91.f});
        m_mainLayer->addChild(macroTitle);

        auto toolsTitle = CCLabelBMFont::create(
            "AXION TOOLS", "bigFont.fnt"
        );
        toolsTitle->setScale(0.42f);
        toolsTitle->setPosition({95.f, 91.f});
        m_mainLayer->addChild(toolsTitle);

        // Создание кнопок
        auto addButton = [&](char const* text, float x, float y) {
            auto sprite = ButtonSprite::create(text);

            auto button = CCMenuItemSpriteExtra::create(
                sprite,
                this,
                menu_selector(AxionPopup::onComingSoon)
            );

            button->setPosition({x, y});
            menu->addChild(button);
        };

        // Макросы — расположение изменено
        addButton("RECORD", -105.f, 48.f);
        addButton("PLAY",     0.f, 48.f);
        addButton("STOP",   105.f, 48.f);

        addButton("SAVE",   -65.f, -5.f);
        addButton("LOAD",    65.f, -5.f);

        addButton("EDIT",     0.f, -55.f);

        // Инструменты
        addButton("SETTINGS", 105.f, -62.f);
        addButton("LIBRARY", -105.f, -62.f);

        // Нижняя информация
        auto status = CCLabelBMFont::create(
            "AXION  |  MACRO SYSTEM",
            "chatFont.fnt"
        );
        status->setScale(0.55f);
        status->setPosition({0.f, -98.f});
        m_mainLayer->addChild(status);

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

// Кнопка Axion в игровом уровне
class $modify(AxionPlayLayer, PlayLayer) {
    bool init(GJGameLevel* level, bool dontCreateObjects) {
        if (!PlayLayer::init(level, dontCreateObjects))
            return false;

        auto winSize =
            CCDirector::sharedDirector()->getWinSize();

        auto menu = CCMenu::create();
        menu->setPosition({0.f, 0.f});

        auto sprite = ButtonSprite::create("AXION");

        auto button = CCMenuItemSpriteExtra::create(
            sprite,
            this,
            menu_selector(AxionPlayLayer::onAxion)
        );

        // Кнопка снизу по центру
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
