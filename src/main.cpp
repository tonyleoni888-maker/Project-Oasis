#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>

using namespace geode::prelude;

class $modify(ProjectOasisMenuLayer, MenuLayer) {
    bool init() {
        if (!MenuLayer::init()) {
            return false;
        }

        auto menu = this->getChildByID("bottom-menu");
        if (!menu) {
            log::warn("Project Oasis: bottom-menu was not found; launch button was skipped.");
            return true;
        }

        auto sprite = CCSprite::createWithSpriteFrameName("GJ_likeBtn_001.png");
        if (!sprite) {
            log::warn("Project Oasis: launch button sprite is unavailable.");
            return true;
        }

        auto button = CCMenuItemSpriteExtra::create(
            sprite,
            this,
            menu_selector(ProjectOasisMenuLayer::onOasisButton)
        );

        if (!button) {
            log::warn("Project Oasis: could not create the launch button.");
            return true;
        }

        button->setID("project-oasis-launch"_spr);
        menu->addChild(button);
        menu->updateLayout();

        log::info("Project Oasis foundation initialized.");
        return true;
    }

    void onOasisButton(CCObject*) {
        FLAlertLayer::create(
            "Project Oasis",
            "The foundation build is running. Editor systems will be added in tested phases.",
            "OK"
        )->show();
    }
};
