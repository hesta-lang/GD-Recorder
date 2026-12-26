#include <Geode/Geode.hpp>
#include <Geode/modify/PauseLayer.hpp>
using namespace geode::prelude;

// Foundation only: this hook does not capture or alter gameplay.
class $modify(GDRecorderPauseLayer, PauseLayer) {
    void customSetup() {
        PauseLayer::customSetup();
        auto menu = this->getChildByID("right-button-menu");
        if (!menu) {
            log::warn("[GD-Recorder] right-button-menu not found");
            return;
        }
        auto resume = typeinfo_cast<CCMenuItemSpriteExtra*>(this->getChildByID("resume-button"));
        if (!resume || !resume->getNormalImage()) {
            log::warn("[GD-Recorder] stock Resume button not found; no substitute icon added");
            return;
        }
        auto icon = typeinfo_cast<CCSprite*>(resume->getNormalImage()->copy());
        if (!icon) return;
        auto button = CCMenuItemSpriteExtra::create(icon, this, menu_selector(GDRecorderPauseLayer::onGDRecorder));
        if (!button) return;
        button->setID("gd-recorder-button");
        menu->addChild(button);
        menu->updateLayout();
    }
    void onGDRecorder(CCObject*) {
        if (!Mod::get()->getSettingValue<bool>("show-status-message")) return;
        FLAlertLayer::create(
            "GD-Recorder",
            "Recorder foundation is installed.\n\nVideo capture, audio routing, microphone capture, and MP4 export are not implemented in this build yet.",
            "Close"
        )->show();
    }
};
