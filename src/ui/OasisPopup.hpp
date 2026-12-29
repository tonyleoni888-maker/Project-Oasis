#pragma once

#include <Geode/Geode.hpp>
#include <Geode/ui/Popup.hpp>
#include "OasisPageModel.hpp"

class OasisPopup final : public geode::Popup {
protected:
    cocos2d::CCLabelBMFont* m_pageTitle = nullptr;
    cocos2d::CCLabelBMFont* m_pageDescription = nullptr;
    cocos2d::CCLabelBMFont* m_levelStats = nullptr;
    int m_objectCount = -1;
    int m_selectedCount = 0;
    int m_triggerCount = 0;
    int m_uniqueGroupCount = 0;
    int m_groupedObjectCount = 0;
    int m_groupMembershipCount = 0;
    std::vector<oasis::GroupSummary> m_groupSummaries;
    cocos2d::CCMenuItemLabel* m_groupPrevButton = nullptr;
    cocos2d::CCMenuItemLabel* m_groupNextButton = nullptr;
    int m_groupPage = 0;

    bool init(int objectCount, int selectedCount, int triggerCount,
        int uniqueGroupCount, int groupedObjectCount, int groupMembershipCount,
        std::vector<oasis::GroupSummary> groupSummaries);
    void onSelectPage(cocos2d::CCObject* sender);
    void refreshPage(int page);

public:
    static OasisPopup* create(int objectCount = -1, int selectedCount = 0, int triggerCount = 0,
        int uniqueGroupCount = 0, int groupedObjectCount = 0, int groupMembershipCount = 0,
        std::vector<oasis::GroupSummary> groupSummaries = {});
};
