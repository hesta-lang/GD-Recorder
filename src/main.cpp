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
    // Use a 9-slice rounded sprite so corners keep their radius at every size.
    auto panel = CCScale9Sprite::create("square02_001.png");
    if (!panel) {
        auto fallback = CCLayerColor::create(color, size.width, size.height);
        if (!fallback) return;
        fallback->setAnchorPoint({0.f, 0.f});
        fallback->setPosition(position);
        parent->addChild(fallback, z);
        return;
    }
    panel->setContentSize(size);
    panel->setColor(ccc3(color.r, color.g, color.b));
    panel->setOpacity(color.a);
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
        if (!Popup::init(400.f, 260.f)) return false;

        // Keep the native Popup title only. A second custom title caused the
        // duplicated heading visible in the previous build.
        this->setTitle("GD-Recorder");
        auto size = m_mainLayer->getContentSize();

        // Cover the default blue interior while leaving Popup's outer frame intact.
        addPanel(m_mainLayer, {0.f, 0.f}, size, ccc4(38, 35, 59, 255), 0);
        addPanel(m_mainLayer, {10.f, 10.f}, {380.f, 163.f}, ccc4(34, 31, 52, 255), 1);
        addPanel(m_mainLayer, {14.f, 14.f}, {108.f, 155.f}, ccc4(29, 27, 46, 255), 2);
        addPanel(m_mainLayer, {125.f, 14.f}, {261.f, 155.f}, ccc4(31, 29, 49, 255), 2);
        addPanel(m_mainLayer, {14.f, 175.f}, {372.f, 19.f}, ccc4(27, 25, 43, 255), 2);
        addPanel(m_mainLayer, {14.f, 172.f}, {372.f, 3.f}, ccc4(222, 83, 130, 255), 3);

        addLabel(m_mainLayer, "ENGINE NOT IMPLEMENTED", {200.f, 184.f}, 0.36f, "bigFont.fnt", ccc3(193, 183, 210), 5);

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

        // Every category receives its own fixed, non-overlapping touch target.
        // Labels are children of the hitbox, so their font width cannot change
        // the clickable area or make adjacent categories steal each other's taps.
        constexpr float firstCenterX = 39.f;
        constexpr float slotStep = 53.67f;
        constexpr float hitboxWidth = 50.f;
        constexpr float hitboxHeight = 36.f;
        for (int i = 0; i < 7; ++i) {
            auto hitbox = CCLayerColor::create(
                ccc4(0, 0, 0, 0), hitboxWidth, hitboxHeight
            );
            if (!hitbox) continue;
            // CCMenuItemSpriteExtra positions its sprite around the menu-item
            // anchor. Explicitly center the layer to avoid the old bottom-left
            // anchor shifting the visible label away from its touch target.
            hitbox->setAnchorPoint({0.5f, 0.5f});

            auto label = CCLabelBMFont::create(kPageNames[i], "bigFont.fnt");
            if (!label) continue;
            label->setAnchorPoint({0.5f, 0.5f});
            label->setScale(0.40f);
            label->setColor(i == m_activePage
                ? ccc3(255, 111, 157)
                : ccc3(235, 235, 245));
            label->setPosition({hitboxWidth / 2.f, hitboxHeight / 2.f});
            hitbox->addChild(label);

            auto button = CCMenuItemSpriteExtra::create(
                hitbox, this, menu_selector(RecorderPopup::onTab)
            );
            if (!button) continue;
            button->setAnchorPoint({0.5f, 0.5f});
            button->setTag(i);
            button->setPosition({
                firstCenterX + static_cast<float>(i) * slotStep, 220.f
            });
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
        addLabel(m_pageContent, kPageNames[page], {68.f, 136.f}, 0.46f, "goldFont.fnt", ccc3(255, 255, 255));
        addLabel(m_pageContent, "OPTIONS", {68.f, 113.f}, 0.40f, "bigFont.fnt", ccc3(235, 119, 157));
        addLabel(m_pageContent, "Changes are stored", {68.f, 87.f}, 0.40f, "bigFont.fnt");
        addLabel(m_pageContent, "on this device.", {68.f, 71.f}, 0.40f, "bigFont.fnt");
        addLabel(m_pageContent, "Recorder status", {68.f, 47.f}, 0.40f, "bigFont.fnt", ccc3(193, 183, 210));
        addLabel(m_pageContent, "UI preview only", {68.f, 30.f}, 0.40f, "bigFont.fnt", ccc3(238, 190, 105));

        // Draw all row backgrounds and labels before adding the interactive menu.
        // This prevents row layers from covering the value buttons.
        float const startY = 146.f;
        constexpr float rowHeight = 32.f;
        for (int i = 0; i < static_cast<int>(m_activeOptions.size()); ++i) {
            auto const& option = m_activeOptions[i];
            float const y = startY - static_cast<float>(i) * rowHeight;

            if (i % 2 == 0) {
                addPanel(m_pageContent, {131.f, y - 12.f}, {241.f, 26.f}, ccc4(43, 40, 64, 255), 0);
            }

            auto label = CCLabelBMFont::create(option.label, "bigFont.fnt");
            if (label) {
                label->setAnchorPoint({0.f, 0.5f});
                label->setScale(0.42f);
                label->setPosition({139.f, y});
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
                auto valueLabel = CCLabelBMFont::create(current.c_str(), "bigFont.fnt");
                if (!valueLabel) continue;
                valueLabel->setScale(0.42f);
                valueLabel->setColor(ccc3(255, 151, 190));

                auto valueButton = CCMenuItemLabel::create(
                    valueLabel, this, menu_selector(RecorderPopup::onOption)
                );
                if (!valueButton) continue;
                valueButton->setTag(i);
                valueButton->setPosition({340.f, startY - static_cast<float>(i) * rowHeight + 10.f});
                controls->addChild(valueButton);
            }
            // Higher z-order than every row and text label.
            m_pageContent->addChild(controls, 20);
        }

        // Interactive values are self-explanatory; omit the footer to preserve
        // clearance beneath the fifth option on Audio and Clips pages.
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
