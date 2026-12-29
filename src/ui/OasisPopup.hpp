#pragma once

#include <Geode/Geode.hpp>
#include <Geode/ui/Popup.hpp>

class OasisPopup final : public geode::Popup {
protected:
    cocos2d::CCLabelBMFont* m_pageTitle = nullptr;
    cocos2d::CCLabelBMFont* m_pageDescription = nullptr;
    cocos2d::CCLabelBMFont* m_levelStats = nullptr;
    int m_objectCount = -1;
    int m_selectedCount = 0;
    int m_triggerCount = 0;

    bool init(int objectCount, int selectedCount, int triggerCount);
    void onSelectPage(cocos2d::CCObject* sender);
    void refreshPage(int page);

public:
    static OasisPopup* create(int objectCount = -1, int selectedCount = 0, int triggerCount = 0);
};
