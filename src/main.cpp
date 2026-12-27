#include <Geode/Geode.hpp>
#include <Geode/modify/PauseLayer.hpp>
#include <Geode/ui/GeodeUI.hpp>

using namespace geode::prelude;

// The pause-menu entry only opens configuration. It never starts recording
// automatically and does not modify gameplay or the stock Resume button.
class $modify(GDRecorderPauseLayer, PauseLayer) {
    void customSetup() {
        PauseLayer::customSetup();

        auto menu = this->getChildByID("right-button-menu");
        if (!menu) {
            log::warn("[GD-Recorder] right-button-menu not found");
            return;
        }

        auto resume = typeinfo_cast<CCMenuItemSpriteExtra*>(
            this->getChildByID("resume-button")
        );
        if (!resume || !resume->getNormalImage()) {
            log::warn("[GD-Recorder] stock Resume button not found; no substitute icon added");
            return;
        }

        auto icon = typeinfo_cast<CCSprite*>(resume->getNormalImage()->copy());
        if (!icon) {
            log::warn("[GD-Recorder] could not clone the stock Resume icon");
            return;
        }

        auto button = CCMenuItemSpriteExtra::create(
            icon,
            this,
            menu_selector(GDRecorderPauseLayer::onGDRecorder)
        );
        if (!button) return;

        button->setID("gd-recorder-button");
        menu->addChild(button);
        menu->updateLayout();
    }

    void onGDRecorder(CCObject*) {
        // Geode owns the settings UI and persists values between sessions.
        // Recording remains unavailable until the capture/encoder backend exists.
        geode::openSettingsPopup(Mod::get(), true);
    }
};
