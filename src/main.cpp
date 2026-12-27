#include <Geode/Geode.hpp>
#include <Geode/modify/PauseLayer.hpp>
#include <Geode/ui/GeodeUI.hpp>

using namespace geode::prelude;

// Temporary white-square entry. The final visual design will be done later.
class $modify(GDRecorderPauseLayer, PauseLayer) {
    void customSetup() {
        PauseLayer::customSetup();

        if (this->getChildByID("gd-recorder-menu")) {
            return;
        }

        auto square = CCLayerColor::create(
            ccc4(255, 255, 255, 255),
            26.f,
            26.f
        );
        if (!square) {
            log::error("[GD-Recorder] Could not create white placeholder");
            return;
        }

        auto item = CCMenuItemSpriteExtra::create(
            square,
            this,
            menu_selector(GDRecorderPauseLayer::onGDRecorder)
        );
        if (!item) {
            log::error("[GD-Recorder] Could not create pause-menu item");
            return;
        }

        item->setID("gd-recorder-button");

        auto menu = CCMenu::create(item, nullptr);
        if (!menu) {
            log::error("[GD-Recorder] Could not create recorder menu");
            return;
        }

        menu->setID("gd-recorder-menu");
        menu->setPosition(CCPointZero);
        menu->setZOrder(1000);

        auto const size = this->getContentSize();
        constexpr float margin = 28.f;
        item->setPosition({size.width - margin, size.height - margin});

        this->addChild(menu, 1000);
        log::info("[GD-Recorder] White placeholder button added");
    }

    void onGDRecorder(CCObject*) {
        // Geode provides the settings panel and persists all declared options.
        // Capture and recording controls are intentionally not active yet.
        geode::openSettingsPopup(Mod::get(), true);
    }
};
