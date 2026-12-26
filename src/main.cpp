#include <Geode/Geode.hpp>
#include <Geode/modify/ProfilePage.hpp>
#include <Geode/modify/GameStatsManager.hpp>
#include <Geode/modify/CCKeyboardDispatcher.hpp>
#include <Geode/modify/LevelInfoLayer.hpp>
#include <Geode/modify/GJBaseGameLayer.hpp>

using namespace geode::prelude;

static bool s_rankSpoof = true;
static bool s_elderBadge = true;
static bool s_unlockGarage = true;
static bool s_copyHack = true;
static bool s_noShake = true;
static bool s_practiceMusic = true;

class LunacyMenuPopup : public geode::Popup<> {
protected:
    bool setup() override {
        this->setTitle("LUNACY // HYPER MASTER [GD 2.2091]");

        auto winSize = m_mainLayer->getContentSize();

        auto bg = CCLayerColor::create({18, 14, 30, 235}, winSize.width - 20.f, winSize.height - 45.f);
        bg->setPosition({10.f, 10.f});
        m_mainLayer->addChild(bg, -1);

        auto author = CCLabelBMFont::create("Creator: Grom | Press INSERT to toggle", "goldFont.fnt");
        author->setScale(0.45f);
        author->setPosition({winSize.width / 2.f, winSize.height - 36.f});
        m_mainLayer->addChild(author);

        float startY = winSize.height - 68.f;
        float stepY = 28.f;

        addToggle("Leaderboard #1 Trophy", &s_rankSpoof, {winSize.width * 0.28f, startY});
        addToggle("Elder Moderator Badge", &s_elderBadge, {winSize.width * 0.28f, startY - stepY});
        addToggle("Unlock All Garage", &s_unlockGarage, {winSize.width * 0.28f, startY - stepY * 2});

        addToggle("Copy Hack (All Levels)", &s_copyHack, {winSize.width * 0.72f, startY});
        addToggle("No Camera Shake", &s_noShake, {winSize.width * 0.72f, startY - stepY});
        addToggle("Practice Music Sync", &s_practiceMusic, {winSize.width * 0.72f, startY - stepY * 2});

        auto statsSpr = ButtonSprite::create("Apply MrSpaghetti+ Stats", "goldFont.fnt", "GJ_button_01.png", 0.75f);
        auto statsBtn = CCMenuItemSpriteExtra::create(statsSpr, this, menu_selector(LunacyMenuPopup::onApplyStats));
        statsBtn->setPosition({winSize.width / 2.f, 34.f});
        m_buttonMenu->addChild(statsBtn);

        return true;
    }

    void addToggle(const char* label, bool* target, CCPoint pos) {
        auto onSpr = CCSprite::createWithSpriteFrameName("GJ_checkOn_001.png");
        auto offSpr = CCSprite::createWithSpriteFrameName("GJ_checkOff_001.png");
        onSpr->setScale(0.75f);
        offSpr->setScale(0.75f);

        auto toggler = CCMenuItemToggler::create(offSpr, onSpr, this, menu_selector(LunacyMenuPopup::onToggle));
        toggler->setUserData(target);
        toggler->toggle(*target);
        toggler->setPosition({pos.x - 75.f, pos.y});
        m_buttonMenu->addChild(toggler);

        auto lbl = CCLabelBMFont::create(label, "bigFont.fnt");
        lbl->setScale(0.36f);
        lbl->setAnchorPoint({0.f, 0.5f});
        lbl->setPosition({pos.x - 56.f, pos.y});
        m_mainLayer->addChild(lbl);
    }

    void onToggle(CCObject* sender) {
        auto toggler = static_cast<CCMenuItemToggler*>(sender);
        bool* target = static_cast<bool*>(toggler->getUserData());
        if (target) {
            *target = !toggler->isToggled();
        }
    }

    void onApplyStats(CCObject*) {
        if (auto gsm = GameStatsManager::sharedState()) {
            gsm->setStat("6", 500000);   // Stars
            gsm->setStat("28", 25000);   // Moons
            gsm->setStat("13", 500000);  // Diamonds
            gsm->setStat("12", 65000);   // User Coins
            gsm->setStat("8", 164);      // Secret Coins
            gsm->setStat("5", 15845);    // Demons
        }
        FLAlertLayer::create("Lunacy HyperMaster", "Stats updated above MrSpaghetti!", "OK")->show();
    }

public:
    static LunacyMenuPopup* create() {
        auto ret = new LunacyMenuPopup();
        if (ret && ret->initAnchored(420.f, 230.f)) {
            ret->autorelease();
            return ret;
        }
        CC_SAFE_DELETE(ret);
        return nullptr;
    }
};

class $modify(LunacyProfilePage, ProfilePage) {
    void loadPageFromUserInfo(GJUserScore* score) {
        if (score && m_ownProfile) {
            if (s_rankSpoof) {
                int customRank = static_cast<int>(Mod::get()->getSettingValue<int64_t>("leaderboard-rank"));
                score->m_playerRank = customRank > 0 ? customRank : 1;
            }
            if (s_elderBadge) {
                int badge = static_cast<int>(Mod::get()->getSettingValue<int64_t>("mod-badge"));
                score->m_modBadge = badge;
            }
        }
        ProfilePage::loadPageFromUserInfo(score);
    }
};

class $modify(LunacyGameStatsManager, GameStatsManager) {
    bool isItemUnlocked(UnlockType type, int key) {
        if (s_unlockGarage) return true;
        return GameStatsManager::isItemUnlocked(type, key);
    }
};

class $modify(LunacyLevelInfoLayer, LevelInfoLayer) {
    bool init(GJGameLevel* level, bool challenge) {
        if (s_copyHack && level) {
            level->m_password = 1;
        }
        return LevelInfoLayer::init(level, challenge);
    }
};

class $modify(LunacyBaseGameLayer, GJBaseGameLayer) {
    void shakeCamera(float duration, float strength, float interval) {
        if (s_noShake) return;
        GJBaseGameLayer::shakeCamera(duration, strength, interval);
    }
};

class $modify(LunacyKeyboardDispatcher, CCKeyboardDispatcher) {
    bool dispatchKeyboardMSG(enumKeyCodes key, bool down, bool arr) {
        if (down && !arr && key == enumKeyCodes::KEY_Insert) {
            if (auto scene = CCDirector::sharedDirector()->getRunningScene()) {
                if (auto existing = scene->getChildByID("lunacy-menu-popup")) {
                    existing->removeFromParent();
                } else {
                    auto popup = LunacyMenuPopup::create();
                    if (popup) {
                        popup->setID("lunacy-menu-popup");
                        popup->show();
                    }
                }
            }
            return true;
        }
        return CCKeyboardDispatcher::dispatchKeyboardMSG(key, down, arr);
    }
};
