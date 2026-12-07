#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>

using namespace geode::prelude;

class AxionPopup : public Popup {
protected:
    bool init() {
        if (!Popup::init(370.f, 250.f))
            return false;

        this->setTitle("AXION CONTROL");

        // Фоновая панель MACRO
        auto macroPanel = CCLayerColor::create(
            {55, 45, 105, 220}, 165.f, 180.f
        );
        macroPanel->setPosition({15.f, 35.f});
        m_mainLayer->addChild(macroPanel, -1);

        // Фоновая панель TOOLS
        auto toolsPanel = CCLayerColor::create(
            {35, 65, 115, 220}, 165.f, 180.f
        );
        toolsPanel->setPosition({190.f, 35.f});
        m_mainLayer->addChild(toolsPanel, -1);

        // Меню кнопок
        auto menu = CCMenu::create();
        menu->setPosition({0.f, 0.f});
        m_mainLayer->addChild(menu, 2);

        // Заголовки панелей
        auto addLabel = [&](char const* text, float x, float y, float scale) {
            auto label = CCLabelBMFont::create(
                text, "bigFont.fnt"
            );

            label->setScale(scale);
            label->setPosition({x, y});
            m_mainLayer->addChild(label, 1);
        };

        addLabel("MACRO", 97.f, 190.f, 0.48f);
        addLabel("TOOLS", 272.f, 190.f, 0.48f);

        // Создание кнопок
        auto addButton = [&](char const* text, float x, float y) {
            auto sprite = ButtonSprite::create(text);
            sprite->setScale(0.65f);

            auto button = CCMenuItemSpriteExtra::create(
                sprite,
                this,
                menu_selector(AxionPopup::onComingSoon)
            );

            button->setPosition({x, y});
            menu->addChild(button);
        };

        // MACRO: две колонки
        addButton("Record", 60.f, 145.f);
        addButton("Play", 140.f, 145.f);

        addButton("Stop", 60.f, 100.f);
        addButton("Edit", 140.f, 100.f);

        addButton("Save", 60.f, 55.f);
        addButton("Load", 140.f, 55.f);

        // TOOLS
        addButton("Settings", 232.f, 145.f);
        addButton("Library", 312.f, 145.f);

        addButton("Render", 272.f, 100.f);
        addButton("More", 272.f, 55.f);

        // Нижняя строка
        auto status = CCLabelBMFont::create(
            "AXION  /  MACRO SYSTEM",
            "chatFont.fnt"
        );

        status->setScale(0.5f);
        status->setPosition({185.f, 17.f});
        m_mainLayer->addChild(status, 1);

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
    bool init(GJGameLevel* level, bool dontCreateObjects) {
        if (!PlayLayer::init(level, dontCreateObjects))
            return false;

        auto winSize =
            CCDirector::sharedDirector()->getWinSize();

        auto menu = CCMenu::create();
        menu->setPosition({0.f, 0.f});

        auto sprite = ButtonSprite::create("AXION");
        sprite->setScale(0.75f);

        auto button = CCMenuItemSpriteExtra::create(
            sprite,
            this,
            menu_selector(AxionPlayLayer::onAxion)
        );

        button->setPosition({
            winSize.width / 2.f,
            28.f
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
