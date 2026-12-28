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

void addPanel(CCNode* parent, CCPoint position, CCSize size, ccColor4B color) {
    auto panel = CCLayerColor::create(color, size.width, size.height);
    if (!panel) return;
    panel->setAnchorPoint({0.f, 0.f});
    panel->setPosition(position);
    parent->addChild(panel);
}

void addLabel(CCNode* parent, char const* value, CCPoint position, float scale,
              char const* font = "chatFont.fnt", ccColor3B color = ccc3(255, 255, 255)) {
    auto label = CCLabelBMFont::create(value, font);
    if (!label) return;
    label->setColor(color);
    label->setScale(scale);
    label->setPosition(position);
    parent->addChild(label);
}
}

class RecorderPopup final : public Popup {
protected:
    int m_activePage = 0;
    CCNode* m_pageContent = nullptr;
    std::vector<RecorderOption> m_activeOptions;

    bool init() {
        if (!Popup::init(500.f, 330.f)) return false;

        this->setTitle("GD-Recorder");
        auto size = m_mainLayer->getContentSize();

        // Jade Counter-inspired layout: top tabs, status strip and two content columns.
        addPanel(m_mainLayer, {15.f, 17.f}, {470.f, 205.f}, ccc4(45, 45, 45, 255));
        addPanel(m_mainLayer, {19.f, 21.f}, {143.f, 197.f}, ccc4(39, 39, 39, 255));
        addPanel(m_mainLayer, {168.f, 21.f}, {313.f, 197.f}, ccc4(39, 39, 39, 255));
        addPanel(m_mainLayer, {19.f, 224.f}, {462.f, 25.f}, ccc4(35, 35, 35, 255));

        addLabel(m_mainLayer, "GD-RECORDER", {size.width / 2.f, 283.f}, 0.62f, "goldFont.fnt");
        addLabel(m_mainLayer, "ENGINE NOT IMPLEMENTED", {250.f, 236.f}, 0.38f, "chatFont.fnt", ccc3(190, 190, 190));

        auto tabs = CCMenu::create();
        tabs->setPosition(CCPointZero);
        tabs->setID("gd-recorder-tabs");
        m_mainLayer->addChild(tabs, 5);

        for (int i = 0; i < 7; ++i) {
            auto sprite = ButtonSprite::create(
                kPageNames[i], "bigFont.fnt",
                i == 0 ? "GJ_button_06.png" : "GJ_button_04.png",
                0.48f
            );
            if (!sprite) continue;
            auto button = CCMenuItemSpriteExtra::create(
                sprite, this, menu_selector(RecorderPopup::onTab)
            );
            button->setTag(i);
            button->setPosition({43.f + static_cast<float>(i) * 69.f, 264.f});
            tabs->addChild(button);
        }

        this->showPage(0);
        return true;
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
        m_mainLayer->addChild(m_pageContent, 4);

        // Left column: selected category and honest feature status.
        addLabel(m_pageContent, kPageNames[page], {90.f, 193.f}, 0.58f, "goldFont.fnt");
        addLabel(m_pageContent, "SETTINGS", {90.f, 163.f}, 0.40f, "chatFont.fnt", ccc3(150, 220, 200));
        addLabel(m_pageContent, "Preferences are saved", {90.f, 129.f}, 0.34f);
        addLabel(m_pageContent, "locally on this device.", {90.f, 113.f}, 0.34f);
        addLabel(m_pageContent, "Recording engine:", {90.f, 76.f}, 0.36f);
        addLabel(m_pageContent, "Not available yet", {90.f, 58.f}, 0.38f, "chatFont.fnt", ccc3(245, 190, 100));

        auto menu = CCMenu::create();
        menu->setPosition(CCPointZero);
        m_pageContent->addChild(menu);

        float const startY = 190.f;
        for (int i = 0; i < static_cast<int>(m_activeOptions.size()); ++i) {
            auto const& option = m_activeOptions[i];
            float const y = startY - static_cast<float>(i) * 36.f;

            if (i % 2 == 0) {
                auto row = CCLayerColor::create(ccc4(48, 48, 48, 255), 300.f, 32.f);
                if (row) {
                    row->setAnchorPoint({0.f, 0.f});
                    row->setPosition({174.f, y - 16.f});
                    m_pageContent->addChild(row);
                }
            }

            auto label = CCLabelBMFont::create(option.label, "chatFont.fnt");
            if (label) {
                label->setAnchorPoint({0.f, 0.5f});
                label->setScale(0.42f);
                label->setPosition({183.f, y});
                m_pageContent->addChild(label);
            }

            auto current = Mod::get()->getSavedValue<std::string>(option.key, option.values.front());
            auto valueSprite = ButtonSprite::create(
                current.c_str(), "bigFont.fnt", "GJ_button_01.png", 0.42f
            );
            if (!valueSprite) continue;

            auto valueButton = CCMenuItemSpriteExtra::create(
                valueSprite, this, menu_selector(RecorderPopup::onOption)
            );
            valueButton->setTag(i);
            valueButton->setPosition({430.f, y});
            menu->addChild(valueButton);
        }

        addLabel(m_pageContent, "Tap a value to change it", {324.f, 34.f}, 0.34f, "chatFont.fnt", ccc3(175, 175, 175));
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

        // The first CCMenu is created by PauseLayer::customSetup for its native controls.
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

        // Preserve the menu's own layout. If it has no layout manager, append
        // after the existing controls using their measured positions.
        float minX = 0.f, maxX = 0.f, minY = 0.f, maxY = 0.f;
        bool hasItems = false;
        for (auto child : CCArrayExt<CCNode*>(menu->getChildren())) {
            if (child == button) continue;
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
        log::info("[GD-Recorder] Button attached to the native pause menu");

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
