#include <Geode/Geode.hpp>
#include <Geode/modify/PauseLayer.hpp>
#include <Geode/ui/GeodeUI.hpp>

using namespace geode::prelude;

// Independent pause-layer button. It does not depend on internal IDs or
// textures belonging to the stock Resume button.
class $modify(GDRecorderPauseLayer, PauseLayer) {
    void customSetup() {
        PauseLayer::customSetup();

        // Avoid adding a second entry if the pause layer is rebuilt.
        if (this->getChildByID("gd-recorder-menu")) {
            return;
        }

        auto label = CCLabelBMFont::create("REC", "bigFont.fnt");
        if (!label) {
            log::error("[GD-Recorder] Could not create REC label");
            return;
        }

        auto item = CCMenuItemLabel::create(
            label,
            this,
            menu_selector(GDRecorderPauseLayer::onGDRecorder)
        );
        if (!item) {
            log::error("[GD-Recorder] Could not create pause-menu item");
            return;
        }

        item->setID("gd-recorder-button");
        item->setScale(0.55f);

        auto menu = CCMenu::create(item, nullptr);
        if (!menu) {
            log::error("[GD-Recorder] Could not create recorder menu");
            return;
        }

        menu->setID("gd-recorder-menu");
        menu->setPosition(CCPointZero);
        menu->setZOrder(1000);

        // Position relative to the PauseLayer bounds: upper-right corner.
        auto const size = this->getContentSize();
        constexpr float margin = 28.f;
        item->setPosition({size.width - margin, size.height - margin});

        this->addChild(menu, 1000);
        log::info("[GD-Recorder] Pause button added at upper-right ({}, {})",
            size.width - margin, size.height - margin);
    }

    void onGDRecorder(CCObject*) {
        // Opens preferences only. Recording is not implemented in this build.
        geode::openSettingsPopup(Mod::get(), true);
    }
};
