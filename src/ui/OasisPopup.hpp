#pragma once

#include <Geode/Geode.hpp>
#include <Geode/ui/Popup.hpp>
#include "OasisPageModel.hpp"
#include "GroupDiagnostics.hpp"
#include "../analysis/LevelAnalyzer.hpp"
#include "../inspector/ObjectInspectorModel.hpp"
#include "../inspector/UndoHistoryModel.hpp"
#include "../inspector/ObjectSearchModel.hpp"
#include <Geode/ui/TextInput.hpp>

class OasisPopup final : public geode::Popup {
protected:
    cocos2d::CCLabelBMFont* m_pageTitle = nullptr;
    cocos2d::CCLabelBMFont* m_pageDescription = nullptr;
    cocos2d::CCLabelBMFont* m_levelStats = nullptr;
    cocos2d::CCLabelBMFont* m_groupDetail = nullptr;
    cocos2d::CCLabelBMFont* m_groupDiagnosticsLabel = nullptr;
    oasis::GroupDiagnostics m_groupDiagnostics;
    oasis::TriggerInspector m_triggerInspector;
    oasis::TriggerTargetInspector m_triggerTargets;
    oasis::LevelAnalysisReport m_levelAnalysis;
    std::vector<cocos2d::CCMenuItemLabel*> m_analyzerFilterButtons;
    cocos2d::CCMenuItemLabel* m_analyzerPrevButton = nullptr;
    cocos2d::CCMenuItemLabel* m_analyzerNextButton = nullptr;
    cocos2d::CCMenuItemLabel* m_analyzerRefreshButton = nullptr;
    oasis::AnalysisFilter m_analysisFilter = oasis::AnalysisFilter::All;
    int m_analysisPage = 0;
    // Fixed seven slots keep button tags aligned with group-page indices.
    std::vector<cocos2d::CCMenuItemLabel*> m_groupSelectButtons;
    std::vector<int> m_groupPageIds;
    cocos2d::CCMenuItemLabel* m_memberPrevButton = nullptr;
    cocos2d::CCMenuItemLabel* m_memberNextButton = nullptr;
    cocos2d::CCMenuItemLabel* m_selectTriggersButton = nullptr;
    cocos2d::CCMenuItemLabel* m_objectRefreshButton = nullptr;
    geode::TextInput* m_objectSearchInput = nullptr;
    cocos2d::CCMenuItemLabel* m_objectTypeButton = nullptr;
    cocos2d::CCMenuItemLabel* m_objectGroupButton = nullptr;
    cocos2d::CCMenuItemLabel* m_searchPrevButton = nullptr;
    cocos2d::CCMenuItemLabel* m_searchNextButton = nullptr;
    cocos2d::CCMenuItemLabel* m_selectSearchResultsButton = nullptr;
    std::vector<oasis::ObjectInspectorRecord> m_objectSearchRecords;
    std::vector<oasis::ObjectInspectorRecord> m_objectSearchResults;
    oasis::ObjectSearchFilter m_objectSearchFilter;
    int m_objectSearchPage = 0;
    cocos2d::CCMenuItemLabel* m_objectPrevButton = nullptr;
    cocos2d::CCMenuItemLabel* m_objectNextButton = nullptr;
    std::vector<oasis::ObjectInspectorRecord> m_objectInspectorRecords;
    std::vector<oasis::ObjectInspectorRecord> m_previousObjectInspectorRecords;
    bool m_hasObjectInspectorSnapshot = false;
    bool m_hasPreviousObjectInspectorSnapshot = false;
    oasis::UndoHistorySnapshot m_undoHistory;
    int m_objectInspectorPage = 0;
    cocos2d::CCMenuItemLabel* m_triggerPrevButton = nullptr;
    cocos2d::CCMenuItemLabel* m_triggerNextButton = nullptr;
    int m_triggerPage = 0;
    int m_selectedGroupId = 0;
    int m_memberPage = 0;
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
    EditorUI* m_editorUI = nullptr;
    LevelEditorLayer* m_editorLayer = nullptr;

    bool init(int objectCount, int selectedCount, int triggerCount,
        int uniqueGroupCount, int groupedObjectCount, int groupMembershipCount,
        std::vector<oasis::GroupSummary> groupSummaries,
        oasis::GroupDiagnostics groupDiagnostics,
        oasis::TriggerInspector triggerInspector,
        oasis::TriggerTargetInspector triggerTargets,
        oasis::LevelAnalysisReport levelAnalysis,
        EditorUI* editorUI, LevelEditorLayer* editorLayer);
    void selectGroupMembers(int groupId);
    void selectTriggerObjects();
    void selectSearchResults();
    bool refreshAnalyzerSnapshot();
    bool refreshObjectInspectorSnapshot();
    void rebuildObjectSearchResults();
    void onSelectPage(cocos2d::CCObject* sender);
    void refreshPage(int page);

public:
    static OasisPopup* create(int objectCount = -1, int selectedCount = 0, int triggerCount = 0,
        int uniqueGroupCount = 0, int groupedObjectCount = 0, int groupMembershipCount = 0,
        std::vector<oasis::GroupSummary> groupSummaries = {},
        oasis::GroupDiagnostics groupDiagnostics = {},
        oasis::TriggerInspector triggerInspector = {},
        oasis::TriggerTargetInspector triggerTargets = {},
        oasis::LevelAnalysisReport levelAnalysis = {},
        EditorUI* editorUI = nullptr, LevelEditorLayer* editorLayer = nullptr);
};
