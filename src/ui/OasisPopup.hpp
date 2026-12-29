#pragma once

#include <Geode/ui/Popup.hpp>

class OasisPopup final : public geode::Popup {
protected:
    cocos2d::CCLabelBMFont* m_pageTitle = nullptr;
    cocos2d::CCLabelBMFont* m_pageDescription = nullptr;

    bool init() override;
    void onSelectPage(cocos2d::CCObject* sender);
    void refreshPage(int page);

public:
    static OasisPopup* create();
};
