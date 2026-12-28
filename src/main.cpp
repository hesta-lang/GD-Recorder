#include <Geode/Geode.hpp>
#include <Geode/modify/PauseLayer.hpp>

using namespace geode::prelude;

namespace {
struct RecorderOption {
    char const* key;
    char const* label;
    std::vector<std::string> values;
};

std::vector<std::vector<RecorderOption>> const& getOptionPages() {
    static const std::vector<std::vector<RecorderOption>> pages = {
        {
            {"profile", "Recording Profile", {"Performance", "Balanced", "Quality", "Custom"}},
            {"start-on-resume", "Start On Resume", {"Off", "On"}},
            {"size-estimate", "File Size Estimate", {"On", "Off"}},
            {"filename-template", "Filename Template", {"Level_Date_Time", "Level_Attempt", "Custom"}}
        },
        {
            {"resolution", "Resolution", {"480p", "720p", "1080p", "1440p", "Native"}},
            {"fps", "Frame Rate", {"30 FPS", "60 FPS"}},
            {"bitrate", "Bitrate", {"3 Mbps", "6 Mbps", "8 Mbps", "12 Mbps", "16 Mbps", "20 Mbps", "30 Mbps"}},
            {"hardware-encoder", "Hardware Encoder", {"On", "Off"}}
        },
        {
            {"audio-source", "Recording Audio", {"Game Audio", "Jukebox Recording"}},
            {"microphone", "Microphone", {"Off", "On"}},
            {"audio-cleaner", "Audio Cleaner", {"Off", "On"}},
            {"cleaner-intensity", "Cleaner Intensity", {"Low", "Medium", "High"}},
            {"audio-monitor", "Audio Monitor", {"On", "Off"}}
        },
        {
            {"export-mic", "Export With Mic", {"On", "Off"}},
            {"export-clean", "Export Without Mic", {"On", "Off"}},
            {"output-location", "Save Location", {"Mod Recordings Folder", "Game Folder"}}
        },
        {
            {"clips-enabled", "Automatic Clips", {"Off", "On"}},
            {"clip-start", "Clip Start", {"50%", "60%", "70%", "80%", "90%"}},
            {"clip-death", "Death Threshold", {"85%", "90%", "95%", "97%", "99%"}},
            {"clip-completion", "Clip On Completion", {"On", "Off"}},
            {"clip-preroll", "Pre-roll", {"0 sec", "1 sec", "2 sec", "3 sec", "5 sec"}}
        },
        {
            {"library-sort", "Sort Recordings", {"Newest First", "Oldest First", "Largest First", "Smallest First"}},
            {"library-size", "Show File Sizes", {"On", "Off"}},
            {"library-date", "Show Recording Date", {"On", "Off"}}
        },
        {
            {"detect-encoder", "Detect Hardware Encoder", {"On", "Off"}},
            {"show-diagnostics", "Show Device Info", {"On", "Off"}}
        }
    };
    return pages;
}

char const* const kPageNames[] = {
    "General", "Video", "Audio", "Export", "Clips", "Library", "Device"
};

void addPanel(CCNode* parent, CCPoint position, CCSize size, ccColor4B color, int z = 0) {
    auto panel = CCLayerColor::create(color, size.width, size.height);
    if (!panel) return;
    panel->setAnchorPoint({0.f, 0.f});
    panel->setPosition(position);
    parent->addChild(panel, z);
}

void addLabel(CCNode* parent, char const* value, CCPoint position, float scale,
              char const* font = "chatFont.fnt", ccColor3B color = ccc3(255, 255, 255), int z = 2) {
    auto label = CCLabelBMFont::create(value, font);
    if (!label) return;
    label->setColor(color);
    label->setScale(scale);
    label->setPosition(position);
    parent->addChild(label, z);
}
}

class RecorderPopup final : public Popup {
protected:
    int m_activePage = 0;
    CCNode* m_pageContent = nullptr;
    CCMenu* m_tabMenu = nullptr;
    std::vector<RecorderOption> m_activeOptions;

    bool init() {
        if (!Popup::init(500.f, 330.f)) return false;

        // Keep the native Popup title only. A second custom title caused the
        // duplicated heading visible in the previous build.
        this->setTitle("GD-Recorder");
        auto size = m_mainLayer->getContentSize();

        // Cover the default blue interior while leaving Popup's outer frame intact.
        addPanel(m_mainLayer, {0.f, 0.f}, size, ccc4(38, 35, 59, 255), 0);
        addPanel(m_mainLayer, {13.f, 14.f}, {474.f, 205.f}, ccc4(34, 31, 52, 255), 1);
        addPanel(m_mainLayer, {17.f, 18.f}, {136.f, 197.f}, ccc4(29, 27, 46, 255), 2);
        addPanel(m_mainLayer, {157.f, 18.f}, {326.f, 197.f}, ccc4(31, 29, 49, 255), 2);
        addPanel(m_mainLayer, {17.f, 220.f}, {466.f, 24.f}, ccc4(27, 25, 43, 255), 2);\n        addPanel(m_mainLayer, {17.f, 217.f}, {466.f, 3.f}, ccc4(222, 83, 130, 255), 3);

        addLabel(m_mainLayer, "SETTINGS", {85.f, 190.f}, 0.42f, "bigFont.fnt", ccc3(235, 119, 157), 5);
        addLabel(m_mainLayer, "Preferences are saved", {85.f, 133.f}, 0.34f);
        addLabel(m_mainLayer, "locally on this device.", {85.f, 117.f}, 0.34f);
        addLabel(m_mainLayer, "Recording engine:", {85.f, 78.f}, 0.34f);
        addLabel(m_mainLayer, "Not available yet", {85.f, 60.f}, 0.36f, "chatFont.fnt", ccc3(238, 190, 105));
        addLabel(m_mainLayer, "ENGINE NOT IMPLEMENTED", {250.f, 232.f}, 0.34f, "bigFont.fnt", ccc3(193, 183, 210), 5);

        this->showPage(0);
        return true;
    }

    void rebuildTabs() {
        if (m_tabMenu) {
            m_tabMenu->removeFromParentAndCleanup(true);
            m_tabMenu = nullptr;
        }

        m_tabMenu = CCMenu::create();
        if (!m_tabMenu) return;
        m_tabMenu->setPosition(CCPointZero);
        m_tabMenu->setID("gd-recorder-tabs");

        // Equal-width slots keep all seven categories inside the popup.
        constexpr float firstX = 39.f;
        constexpr float stepX = 70.3f;
        for (int i = 0; i < 7; ++i) {
            auto sprite = ButtonSprite::create(
                kPageNames[i], "bigFont.fnt",
                i == m_activePage ? "GJ_button_06.png" : "GJ_button_04.png",
                0.34f
            );
            if (!sprite) continue;
            auto button = CCMenuItemSpriteExtra::create(
                sprite, this, menu_selector(RecorderPopup::onTab)
            );
            if (!button) continue;
            button->setTag(i);
            button->setPosition({firstX + static_cast<float>(i) * stepX, 264.f});
            m_tabMenu->addChild(button);
        }
        m_mainLayer->addChild(m_tabMenu, 20);
    }

    void showPage(int page) {
        auto const& pages = getOptionPages();
        if (page < 0 || page >= static_cast<int>(pages.size())) return;
        m_activePage = page;
        m_activeOptions = pages[page];

        if (m_pageContent) {
            m_pageContent->removeFromParentAndCleanup(true);
            m_pageContent = nullptr;
        }

        m_pageContent = CCNode::create();
        m_pageContent->setID("gd-recorder-page-content");
        m_mainLayer->addChild(m_pageContent, 5);

        // Left information column.
        addLabel(m_pageContent, kPageNames[page], {86.f, 181.f}, 0.52f, "goldFont.fnt", ccc3(255, 255, 255));
        addLabel(m_pageContent, "OPTIONS", {86.f, 151.f}, 0.38f, "bigFont.fnt", ccc3(235, 119, 157));
        addLabel(m_pageContent, "Changes are stored", {86.f, 119.f}, 0.31f);
        addLabel(m_pageContent, "on this device.", {86.f, 103.f}, 0.31f);
        addLabel(m_pageContent, "Recorder status", {86.f, 69.f}, 0.34f, "bigFont.fnt", ccc3(193, 183, 210));
        addLabel(m_pageContent, "UI preview only", {86.f, 51.f}, 0.34f, "bigFont.fnt", ccc3(238, 190, 105));

        // Draw all row backgrounds and labels before adding the interactive menu.
        // This prevents row layers from covering the value buttons.
        float const startY = 184.f;
        constexpr float rowHeight = 42.f;
        for (int i = 0; i < static_cast<int>(m_activeOptions.size()); ++i) {
            auto const& option = m_activeOptions[i];
            float const y = startY - static_cast<float>(i) * rowHeight;

            if (i % 2 == 0) {
                addPanel(m_pageContent, {165.f, y - 17.f}, {310.f, 35.f}, ccc4(43, 40, 64, 255), 0);
            }

            auto label = CCLabelBMFont::create(option.label, "bigFont.fnt");
            if (label) {
                label->setAnchorPoint({0.f, 0.5f});
                label->setScale(0.36f);
                label->setPosition({177.f, y});
                m_pageContent->addChild(label, 2);
            }
        }

        auto controls = CCMenu::create();
        if (controls) {
            controls->setPosition(CCPointZero);
            controls->setID("gd-recorder-option-controls");

            for (int i = 0; i < static_cast<int>(m_activeOptions.size()); ++i) {
                auto const& option = m_activeOptions[i];
                if (option.values.empty()) continue;

                auto current = Mod::get()->getSavedValue<std::string>(option.key, option.values.front());
                auto valueSprite = ButtonSprite::create(
                    current.c_str(), "bigFont.fnt", "GJ_button_01.png", 0.34f
                );
                if (!valueSprite) continue;

                auto valueButton = CCMenuItemSpriteExtra::create(
                    valueSprite, this, menu_selector(RecorderPopup::onOption)
                );
                if (!valueButton) continue;
                valueButton->setTag(i);
                valueButton->setPosition({430.f, startY - static_cast<float>(i) * rowHeight});
                controls->addChild(valueButton);
            }
            // Higher z-order than every row and text label.
            m_pageContent->addChild(controls, 20);
        }

        addLabel(m_pageContent, "Tap a value to cycle options", {320.f, 28.f}, 0.31f,
                 "chatFont.fnt", ccc3(175, 175, 175), 3);
        this->rebuildTabs();
    }

    void onTab(CCObject* sender) {
        this->showPage(static_cast<CCNode*>(sender)->getTag());
    }

    void onOption(CCObject* sender) {
        int index = static_cast<CCNode*>(sender)->getTag();
        if (index < 0 || index >= static_cast<int>(m_activeOptions.size())) return;

        auto const& option = m_activeOptions[index];
        if (option.values.empty()) return;

        auto current = Mod::get()->getSavedValue<std::string>(option.key, option.values.front());
        auto it = std::find(option.values.begin(), option.values.end(), current);
        size_t next = it == option.values.end()
            ? 0
            : (static_cast<size_t>(std::distance(option.values.begin(), it)) + 1) % option.values.size();

        Mod::get()->setSavedValue<std::string>(option.key, option.values[next]);
        this->showPage(m_activePage);
    }

public:
    static RecorderPopup* create() {
        auto ret = new RecorderPopup();
        if (ret && ret->init()) {
            ret->autorelease();
            return ret;
        }
        CC_SAFE_DELETE(ret);
        return nullptr;
    }
};

class $modify(GDRecorderPauseLayer, PauseLayer) {
    void customSetup() {
        PauseLayer::customSetup();

        auto mainLayer = this->getChildByType<CCLayer>(0);
        if (!mainLayer) {
            log::error("[GD-Recorder] PauseLayer main layer not found");
            return;
        }

        auto menu = mainLayer->getChildByType<CCMenu>(0);
        if (!menu) {
            log::error("[GD-Recorder] Native pause menu not found");
            return;
        }
        if (menu->getChildByID("gd-recorder-button")) return;

        auto square = CCLayerColor::create(ccc4(255, 255, 255, 255), 24.f, 24.f);
        if (!square) return;

        auto button = CCMenuItemSpriteExtra::create(
            square, this, menu_selector(GDRecorderPauseLayer::onGDRecorder)
        );
        if (!button) return;
        button->setID("gd-recorder-button");

        float minX = 0.f, maxX = 0.f, minY = 0.f, maxY = 0.f;
        bool hasItems = false;
        for (auto child : CCArrayExt<CCNode*>(menu->getChildren())) {
            auto pos = child->getPosition();
            if (!hasItems) {
                minX = maxX = pos.x;
                minY = maxY = pos.y;
                hasItems = true;
            } else {
                minX = std::min(minX, pos.x);
                maxX = std::max(maxX, pos.x);
                minY = std::min(minY, pos.y);
                maxY = std::max(maxY, pos.y);
            }
        }

        menu->addChild(button);
        if (hasItems) {
            if ((maxX - minX) >= (maxY - minY)) {
                button->setPosition({maxX + 34.f, (minY + maxY) / 2.f});
            } else {
                button->setPosition({(minX + maxX) / 2.f, minY - 34.f});
            }
        }
        menu->updateLayout();
        log::info("[GD-Recorder] Button attached to native pause menu");
    }

    void onGDRecorder(CCObject*) {
        log::info("[GD-Recorder] Pause button pressed");
        auto popup = RecorderPopup::create();
        if (!popup) {
            log::error("[GD-Recorder] Popup creation failed");
            FLAlertLayer::create("GD-Recorder", "Could not create the recorder panel.", "OK")->show();
            return;
        }
        popup->show();
    }
};
