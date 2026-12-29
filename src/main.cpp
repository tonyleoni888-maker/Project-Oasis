#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>

#include "ui/OasisPopup.hpp"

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

        auto label = CCLabelBMFont::create("OASIS", "goldFont.fnt");
        if (!label) {
            log::warn("Project Oasis: launch label could not be created.");
            return true;
        }
        label->setScale(0.55f);

        auto button = CCMenuItemLabel::create(
            label,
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

        log::info("Project Oasis control-center button initialized.");
        return true;
    }

    void onOasisButton(CCObject*) {
        auto popup = OasisPopup::create();
        if (!popup) {
            FLAlertLayer::create(
                "Project Oasis",
                "The control center could not be initialized. Check the Geode log for details.",
                "OK"
            )->show();
            return;
        }

        popup->show();
    }
};
