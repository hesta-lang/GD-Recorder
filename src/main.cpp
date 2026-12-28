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
}

class RecorderPopup final : public Popup {
protected:
    int m_activePage = 0;
    CCNode* m_pageContent = nullptr;
    std::vector<RecorderOption> m_activeOptions;

    bool init() {
        if (!Popup::init(440.f, 300.f))
            return false;

        this->setTitle("GD-Recorder");
        auto win = m_mainLayer->getContentSize();

        auto subtitle = CCLabelBMFont::create(
            "Recorder Preferences",
            "goldFont.fnt"
        );
        if (subtitle) {
            subtitle->setScale(0.48f);
            subtitle->setPosition({win.width / 2.f, win.height / 2.f + 104.f});
            m_mainLayer->addChild(subtitle);
        }

        auto tabs = CCMenu::create();
        tabs->setPosition(CCPointZero);
        tabs->setID("gd-recorder-tabs");
        m_mainLayer->addChild(tabs, 5);

        float tabX = win.width / 2.f - 143.f;
        float tabY = win.height / 2.f + 65.f;
        for (int i = 0; i < 7; ++i) {
            auto sprite = ButtonSprite::create(
                kPageNames[i],
                "bigFont.fnt",
                "GJ_button_04.png",
                0.55f
            );
            if (!sprite) continue;
            auto button = CCMenuItemSpriteExtra::create(
                sprite,
                this,
                menu_selector(RecorderPopup::onTab)
            );
            button->setTag(i);
            button->setPosition({tabX, tabY - static_cast<float>(i) * 31.f});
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

        auto win = CCDirector::sharedDirector()->getWinSize();
        m_pageContent = CCNode::create();
        m_pageContent->setID("gd-recorder-page-content");
        m_mainLayer->addChild(m_pageContent, 4);

        auto heading = CCLabelBMFont::create(kPageNames[page], "goldFont.fnt");
        if (heading) {
            heading->setScale(0.62f);
            heading->setPosition({win.width / 2.f + 63.f, win.height / 2.f + 67.f});
            m_pageContent->addChild(heading);
        }

        auto menu = CCMenu::create();
        menu->setPosition(CCPointZero);
        m_pageContent->addChild(menu);

        float const startY = win.height / 2.f + 34.f;
        for (int i = 0; i < static_cast<int>(m_activeOptions.size()); ++i) {
            auto const& option = m_activeOptions[i];
            float y = startY - static_cast<float>(i) * 34.f;

            auto label = CCLabelBMFont::create(option.label, "chatFont.fnt");
            if (label) {
                label->setAnchorPoint({0.f, 0.5f});
                label->setScale(0.52f);
                label->setPosition({win.width / 2.f - 37.f, y});
                m_pageContent->addChild(label);
            }

            auto current = Mod::get()->getSavedValue<std::string>(
                option.key,
                option.values.front()
            );
            auto valueSprite = ButtonSprite::create(
                current.c_str(),
                "bigFont.fnt",
                "GJ_button_01.png",
                0.48f
            );
            if (!valueSprite) continue;

            auto valueButton = CCMenuItemSpriteExtra::create(
                valueSprite,
                this,
                menu_selector(RecorderPopup::onOption)
            );
            valueButton->setTag(i);
            valueButton->setPosition({win.width / 2.f + 126.f, y});
            menu->addChild(valueButton);
        }

        auto hint = CCLabelBMFont::create(
            "Tap a value to cycle through options",
            "chatFont.fnt"
        );
        if (hint) {
            hint->setScale(0.38f);
            hint->setOpacity(170);
            hint->setPosition({win.width / 2.f + 62.f, win.height / 2.f - 105.f});
            m_pageContent->addChild(hint);
        }
    }

    void onTab(CCObject* sender) {
        auto item = static_cast<CCNode*>(sender);
        this->showPage(item->getTag());
    }

    void onOption(CCObject* sender) {
        auto item = static_cast<CCNode*>(sender);
        int index = item->getTag();
        if (index < 0 || index >= static_cast<int>(m_activeOptions.size())) return;

        auto const& option = m_activeOptions[index];
        if (option.values.empty()) return;

        auto current = Mod::get()->getSavedValue<std::string>(
            option.key,
            option.values.front()
        );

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

        if (this->getChildByID("gd-recorder-button")) return;

        auto square = CCLayerColor::create(
            ccc4(255, 255, 255, 255),
            24.f,
            24.f
        );
        if (!square) {
            log::error("[GD-Recorder] Failed to create placeholder square");
            return;
        }

        auto button = CCMenuItemSpriteExtra::create(
            square,
            this,
            menu_selector(GDRecorderPauseLayer::onGDRecorder)
        );
        if (!button) return;
        button->setID("gd-recorder-button");

        // In Geometry Dash 2.2091, Node IDs are attached to PauseLayer's
        // "main-layer", not to PauseLayer itself. Resolve that container first.
        CCNode* mainLayer = this->getChildByID("main-layer");
        if (!mainLayer) {
            // Keep the button usable even when geode.node-ids is not installed.
            mainLayer = this->getChildByType<CCLayer>(0);
        }
        if (!mainLayer) {
            log::error("[GD-Recorder] Could not resolve PauseLayer main layer");
            return;
        }

        CCMenu* menu = typeinfo_cast<CCMenu*>(mainLayer->getChildByID("right-button-menu"));
        if (!menu) menu = typeinfo_cast<CCMenu*>(mainLayer->getChildByID("left-button-menu"));
        if (!menu) menu = typeinfo_cast<CCMenu*>(mainLayer->getChildByID("center-button-menu"));

        if (menu) {
            menu->addChild(button);
            menu->updateLayout();
            log::info("[GD-Recorder] Placeholder inserted into vanilla pause menu");
            return;
        }

        // Node IDs may not be available. Create a small menu in the same
        // right-side area used by the vanilla pause-menu controls.
        auto winSize = CCDirector::sharedDirector()->getWinSize();
        auto fallbackMenu = CCMenu::create();
        fallbackMenu->setID("gd-recorder-fallback-menu");
        fallbackMenu->setPosition({winSize.width - 36.f, winSize.height / 2.f});
        fallbackMenu->addChild(button);
        mainLayer->addChild(fallbackMenu, 20);
        log::warn("[GD-Recorder] Vanilla menu IDs unavailable; using right-side fallback position");
    }

    void onGDRecorder(CCObject*) {
        auto popup = RecorderPopup::create();
        if (!popup) {
            FLAlertLayer::create("GD-Recorder", "Could not create the recorder panel.", "OK")->show();
            return;
        }
        popup->show();
    }
};
