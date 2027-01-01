#include "OasisPopup.hpp"
#include "OasisPageModel.hpp"
#include "GroupDiagnostics.hpp"
#include "../analysis/LevelAnalyzer.hpp"
#include "../inspector/UndoHistoryModel.hpp"
#include "../inspector/ObjectSearchModel.hpp"

#include <Geode/Geode.hpp>

#include <algorithm>
#include <iterator>
#include <string>
#include <unordered_set>

using namespace geode::prelude;

bool OasisPopup::init(int objectCount, int selectedCount, int triggerCount,
    int uniqueGroupCount, int groupedObjectCount, int groupMembershipCount,
    std::vector<oasis::GroupSummary> groupSummaries,
    oasis::GroupDiagnostics groupDiagnostics,
    oasis::TriggerInspector triggerInspector,
    oasis::TriggerTargetInspector triggerTargets,
    oasis::LevelAnalysisReport levelAnalysis,
    EditorUI* editorUI, LevelEditorLayer* editorLayer) {
    if (!Popup::init(430.f, 260.f)) {
        return false;
    }

    m_objectCount = objectCount;
    m_selectedCount = selectedCount;
    m_triggerCount = triggerCount;
    m_uniqueGroupCount = uniqueGroupCount;
    m_groupedObjectCount = groupedObjectCount;
    m_groupMembershipCount = groupMembershipCount;
    m_groupSummaries = std::move(groupSummaries);
    m_groupDiagnostics = std::move(groupDiagnostics);
    m_triggerInspector = std::move(triggerInspector);
    m_triggerTargets = std::move(triggerTargets);
    m_levelAnalysis = std::move(levelAnalysis);
    m_editorUI = editorUI;
    m_editorLayer = editorLayer;
    this->setTitle("PROJECT OASIS", "goldFont.fnt", 0.7f, 20.f);

    auto const size = m_mainLayer->getContentSize();

    m_pageTitle = CCLabelBMFont::create("", "goldFont.fnt");
    if (!m_pageTitle) {
        return false;
    }
    m_pageTitle->setScale(0.7f);
    m_pageTitle->setPosition(ccp(size.width / 2.f, size.height - 90.f));
    m_mainLayer->addChild(m_pageTitle);

    m_pageDescription = CCLabelBMFont::create("", "bigFont.fnt");
    if (!m_pageDescription) {
        return false;
    }
    m_pageDescription->setScale(0.48f);
    m_pageDescription->setPosition(ccp(size.width / 2.f, size.height / 2.f + 8.f));
    m_mainLayer->addChild(m_pageDescription);

    m_groupDetail = CCLabelBMFont::create("", "bigFont.fnt");
    if (!m_groupDetail) return false;
    m_groupDetail->setScale(0.38f);
    m_groupDetail->setPosition(ccp(size.width / 2.f, 82.f));
    m_groupDetail->setVisible(false);
    m_mainLayer->addChild(m_groupDetail);

    m_groupDiagnosticsLabel = CCLabelBMFont::create("", "bigFont.fnt");
    if (!m_groupDiagnosticsLabel) return false;
    m_groupDiagnosticsLabel->setScale(0.30f);
    m_groupDiagnosticsLabel->setPosition(ccp(size.width / 2.f, 42.f));
    m_groupDiagnosticsLabel->setVisible(false);
    m_mainLayer->addChild(m_groupDiagnosticsLabel);

    m_levelStats = CCLabelBMFont::create("", "bigFont.fnt");
    if (!m_levelStats) {
        return false;
    }
    m_levelStats->setScale(0.42f);
    m_levelStats->setPosition(ccp(size.width / 2.f, 66.f));
    m_mainLayer->addChild(m_levelStats);

    auto navMenu = CCMenu::create();
    if (!navMenu) {
        return false;
    }
    navMenu->setPosition(ccp(size.width / 2.f, size.height / 2.f));
    m_mainLayer->addChild(navMenu);

    constexpr char const* labels[] = {
        "OVERVIEW",
        "EDITOR",
        "ART",
        "3D / AI",
        "GROUPS",
        "ANALYZE",
    };
    constexpr char const* ids[] = {
        "project-oasis-tab-overview",
        "project-oasis-tab-editor",
        "project-oasis-tab-art",
        "project-oasis-tab-pipeline",
        "project-oasis-tab-groups",
        "project-oasis-tab-analyze",
    };

    for (int i = 0; i < 6; ++i) {
        auto label = CCLabelBMFont::create(labels[i], "bigFont.fnt");
        if (!label) {
            continue;
        }
        label->setScale(0.48f);

        auto button = CCMenuItemLabel::create(
            label,
            this,
            menu_selector(OasisPopup::onSelectPage)
        );
        if (!button) {
            continue;
        }

        button->setTag(i == 5 ? 12 : i);
        button->setID(ids[i]);
        button->setPosition(ccp(-165.f + static_cast<float>(i) * 66.f, -100.f));
        navMenu->addChild(button);
    }

    auto prevLabel = CCLabelBMFont::create("GROUP PREV", "bigFont.fnt");
    auto nextLabel = CCLabelBMFont::create("GROUP NEXT", "bigFont.fnt");
    if (prevLabel && nextLabel) {
        prevLabel->setScale(0.42f);
        nextLabel->setScale(0.42f);
        m_groupPrevButton = CCMenuItemLabel::create(
            prevLabel, this, menu_selector(OasisPopup::onSelectPage)
        );
        m_groupNextButton = CCMenuItemLabel::create(
            nextLabel, this, menu_selector(OasisPopup::onSelectPage)
        );
        if (m_groupPrevButton && m_groupNextButton) {
            m_groupPrevButton->setTag(5);
            m_groupNextButton->setTag(6);
            m_groupPrevButton->setID("project-oasis-group-prev");
            m_groupNextButton->setID("project-oasis-group-next");
            m_groupPrevButton->setPosition(ccp(-65.f, -65.f));
            m_groupNextButton->setPosition(ccp(65.f, -65.f));
            navMenu->addChild(m_groupPrevButton);
            navMenu->addChild(m_groupNextButton);
        } else {
            m_groupPrevButton = nullptr;
            m_groupNextButton = nullptr;
        }
    }

    for (int i = 0; i < 7; ++i) {
        auto groupLabel = CCLabelBMFont::create("GROUP", "bigFont.fnt");
        if (!groupLabel) {
            m_groupSelectButtons.push_back(nullptr);
            continue;
        }
        groupLabel->setScale(0.38f);
        auto groupButton = CCMenuItemLabel::create(
            groupLabel, this, menu_selector(OasisPopup::onSelectPage)
        );
        if (!groupButton) {
            m_groupSelectButtons.push_back(nullptr);
            continue;
        }
        groupButton->setTag(100 + i);
        groupButton->setPosition(ccp(-165.f + static_cast<float>(i % 4) * 110.f,
            -2.f - static_cast<float>(i / 4) * 24.f));
        groupButton->setVisible(false);
        navMenu->addChild(groupButton);
        m_groupSelectButtons.push_back(groupButton);
    }

    auto memberPrevLabel = CCLabelBMFont::create("MEMBER PREV", "bigFont.fnt");
    auto memberNextLabel = CCLabelBMFont::create("MEMBER NEXT", "bigFont.fnt");
    if (memberPrevLabel && memberNextLabel) {
        memberPrevLabel->setScale(0.38f);
        memberNextLabel->setScale(0.38f);
        m_memberPrevButton = CCMenuItemLabel::create(
            memberPrevLabel, this, menu_selector(OasisPopup::onSelectPage)
        );
        m_memberNextButton = CCMenuItemLabel::create(
            memberNextLabel, this, menu_selector(OasisPopup::onSelectPage)
        );
        if (m_memberPrevButton && m_memberNextButton) {
            m_memberPrevButton->setTag(7);
            m_memberNextButton->setTag(8);
            m_memberPrevButton->setPosition(ccp(-85.f, -82.f));
            m_memberNextButton->setPosition(ccp(85.f, -82.f));
            m_memberPrevButton->setVisible(false);
            m_memberNextButton->setVisible(false);
            navMenu->addChild(m_memberPrevButton);
            navMenu->addChild(m_memberNextButton);
        } else {
            m_memberPrevButton = nullptr;
            m_memberNextButton = nullptr;
        }
    }

    auto triggerSelectLabel = CCLabelBMFont::create("SELECT TRIGGERS", "bigFont.fnt");
    if (triggerSelectLabel) {
        triggerSelectLabel->setScale(0.42f);
        m_selectTriggersButton = CCMenuItemLabel::create(
            triggerSelectLabel, this, menu_selector(OasisPopup::onSelectPage)
        );
        if (m_selectTriggersButton) {
            m_selectTriggersButton->setTag(9);
            m_selectTriggersButton->setID("project-oasis-select-triggers");
            m_selectTriggersButton->setPosition(ccp(0.f, -66.f));
            m_selectTriggersButton->setVisible(false);
            navMenu->addChild(m_selectTriggersButton);
        }
    }

    auto objectPrevLabel = CCLabelBMFont::create("OBJ PREV", "bigFont.fnt");
    auto objectNextLabel = CCLabelBMFont::create("OBJ NEXT", "bigFont.fnt");
    auto objectRefreshLabel = CCLabelBMFont::create("REFRESH + DIFF", "bigFont.fnt");
    if (objectPrevLabel && objectNextLabel && objectRefreshLabel) {
        objectPrevLabel->setScale(0.34f);
        objectNextLabel->setScale(0.34f);
        objectRefreshLabel->setScale(0.34f);
        m_objectPrevButton = CCMenuItemLabel::create(
            objectPrevLabel, this, menu_selector(OasisPopup::onSelectPage)
        );
        m_objectNextButton = CCMenuItemLabel::create(
            objectNextLabel, this, menu_selector(OasisPopup::onSelectPage)
        );
        m_objectRefreshButton = CCMenuItemLabel::create(
            objectRefreshLabel, this, menu_selector(OasisPopup::onSelectPage)
        );
        if (m_objectPrevButton && m_objectNextButton && m_objectRefreshButton) {
            m_objectPrevButton->setTag(28);
            m_objectNextButton->setTag(29);
            m_objectRefreshButton->setTag(27);
            m_objectPrevButton->setID("project-oasis-object-prev");
            m_objectNextButton->setID("project-oasis-object-next");
            m_objectRefreshButton->setID("project-oasis-object-refresh");
            m_objectPrevButton->setPosition(ccp(-142.f, -66.f));
            m_objectNextButton->setPosition(ccp(-72.f, -66.f));
            m_objectRefreshButton->setPosition(ccp(145.f, -66.f));
            m_objectPrevButton->setVisible(false);
            m_objectNextButton->setVisible(false);
            m_objectRefreshButton->setVisible(false);
            navMenu->addChild(m_objectPrevButton);
            navMenu->addChild(m_objectNextButton);
            navMenu->addChild(m_objectRefreshButton);
        } else {
            m_objectPrevButton = nullptr;
            m_objectNextButton = nullptr;
            m_objectRefreshButton = nullptr;
        }
    }

    m_objectSearchInput = geode::TextInput::create(190.f, "Search objects, groups, targets...");
    if (m_objectSearchInput) {
        m_objectSearchInput->setID("project-oasis-object-search-input");
        m_objectSearchInput->setMaxCharCount(48);
        m_objectSearchInput->setPosition(ccp(0.f, -22.f));
        m_objectSearchInput->setVisible(false);
        m_objectSearchInput->setCallback([this](std::string const& value) {
            m_objectSearchFilter.query = value;
            rebuildObjectSearchResults();
            refreshPage(static_cast<int>(oasis::OasisPage::Editor));
        });
        m_mainLayer->addChild(m_objectSearchInput, 5);
    }

    auto typeLabel = CCLabelBMFont::create("TYPE: ALL", "bigFont.fnt");
    auto groupLabel = CCLabelBMFont::create("GROUP: ALL", "bigFont.fnt");
    auto searchPrevLabel = CCLabelBMFont::create("SEARCH PREV", "bigFont.fnt");
    auto searchNextLabel = CCLabelBMFont::create("SEARCH NEXT", "bigFont.fnt");
    if (typeLabel && groupLabel && searchPrevLabel && searchNextLabel) {
        typeLabel->setScale(0.34f);
        groupLabel->setScale(0.34f);
        searchPrevLabel->setScale(0.32f);
        searchNextLabel->setScale(0.32f);
        m_objectTypeButton = CCMenuItemLabel::create(
            typeLabel, this, menu_selector(OasisPopup::onSelectPage)
        );
        m_objectGroupButton = CCMenuItemLabel::create(
            groupLabel, this, menu_selector(OasisPopup::onSelectPage)
        );
        m_searchPrevButton = CCMenuItemLabel::create(
            searchPrevLabel, this, menu_selector(OasisPopup::onSelectPage)
        );
        m_searchNextButton = CCMenuItemLabel::create(
            searchNextLabel, this, menu_selector(OasisPopup::onSelectPage)
        );
        if (m_objectTypeButton && m_objectGroupButton && m_searchPrevButton && m_searchNextButton) {
            m_objectTypeButton->setTag(30);
            m_objectGroupButton->setTag(31);
            m_searchPrevButton->setTag(32);
            m_searchNextButton->setTag(33);
            m_objectTypeButton->setID("project-oasis-object-type-filter");
            m_objectGroupButton->setID("project-oasis-object-group-filter");
            m_searchPrevButton->setID("project-oasis-search-prev");
            m_searchNextButton->setID("project-oasis-search-next");
            m_objectTypeButton->setPosition(ccp(-100.f, -45.f));
            m_objectGroupButton->setPosition(ccp(100.f, -45.f));
            m_searchPrevButton->setPosition(ccp(-80.f, -84.f));
            m_searchNextButton->setPosition(ccp(80.f, -84.f));
            m_objectTypeButton->setVisible(false);
            m_objectGroupButton->setVisible(false);
            m_searchPrevButton->setVisible(false);
            m_searchNextButton->setVisible(false);
            navMenu->addChild(m_objectTypeButton);
            navMenu->addChild(m_objectGroupButton);
            navMenu->addChild(m_searchPrevButton);
            navMenu->addChild(m_searchNextButton);
        } else {
            m_objectTypeButton = nullptr;
            m_objectGroupButton = nullptr;
            m_searchPrevButton = nullptr;
            m_searchNextButton = nullptr;
        }
    }

    auto selectSearchLabel = CCLabelBMFont::create("SELECT PAGE", "bigFont.fnt");
    if (selectSearchLabel) {
        selectSearchLabel->setScale(0.34f);
        m_selectSearchResultsButton = CCMenuItemLabel::create(
            selectSearchLabel, this, menu_selector(OasisPopup::onSelectPage)
        );
        if (m_selectSearchResultsButton) {
            m_selectSearchResultsButton->setTag(34);
            m_selectSearchResultsButton->setID("project-oasis-select-search-page");
            m_selectSearchResultsButton->setPosition(ccp(0.f, -84.f));
            m_selectSearchResultsButton->setVisible(false);
            navMenu->addChild(m_selectSearchResultsButton);
        }
    }

    auto triggerPrevLabel = CCLabelBMFont::create("TRIGGER PREV", "bigFont.fnt");
    auto triggerNextLabel = CCLabelBMFont::create("TRIGGER NEXT", "bigFont.fnt");
    if (triggerPrevLabel && triggerNextLabel) {
        triggerPrevLabel->setScale(0.36f);
        triggerNextLabel->setScale(0.36f);
        m_triggerPrevButton = CCMenuItemLabel::create(
            triggerPrevLabel, this, menu_selector(OasisPopup::onSelectPage)
        );
        m_triggerNextButton = CCMenuItemLabel::create(
            triggerNextLabel, this, menu_selector(OasisPopup::onSelectPage)
        );
        if (m_triggerPrevButton && m_triggerNextButton) {
            m_triggerPrevButton->setTag(10);
            m_triggerNextButton->setTag(11);
            m_triggerPrevButton->setID("project-oasis-trigger-prev");
            m_triggerNextButton->setID("project-oasis-trigger-next");
            m_triggerPrevButton->setPosition(ccp(-76.f, -44.f));
            m_triggerNextButton->setPosition(ccp(76.f, -44.f));
            m_triggerPrevButton->setVisible(false);
            m_triggerNextButton->setVisible(false);
            navMenu->addChild(m_triggerPrevButton);
            navMenu->addChild(m_triggerNextButton);
        } else {
            m_triggerPrevButton = nullptr;
            m_triggerNextButton = nullptr;
        }
    }

    constexpr char const* analyzerLabels[] = { "ALL", "ERRORS", "WARN", "INFO" };
    for (int i = 0; i < 4; ++i) {
        auto label = CCLabelBMFont::create(analyzerLabels[i], "bigFont.fnt");
        if (!label) {
            m_analyzerFilterButtons.push_back(nullptr);
            continue;
        }
        label->setScale(0.40f);
        auto button = CCMenuItemLabel::create(
            label, this, menu_selector(OasisPopup::onSelectPage)
        );
        if (!button) {
            m_analyzerFilterButtons.push_back(nullptr);
            continue;
        }
        button->setTag(20 + i);
        button->setID("project-oasis-analyzer-filter-" + std::to_string(i));
        button->setPosition(ccp(-126.f + static_cast<float>(i) * 84.f, 52.f));
        button->setVisible(false);
        navMenu->addChild(button);
        m_analyzerFilterButtons.push_back(button);
    }

    auto analyzerPrevLabel = CCLabelBMFont::create("PREV", "bigFont.fnt");
    auto analyzerNextLabel = CCLabelBMFont::create("NEXT", "bigFont.fnt");
    if (analyzerPrevLabel && analyzerNextLabel) {
        analyzerPrevLabel->setScale(0.40f);
        analyzerNextLabel->setScale(0.40f);
        m_analyzerPrevButton = CCMenuItemLabel::create(
            analyzerPrevLabel, this, menu_selector(OasisPopup::onSelectPage)
        );
        m_analyzerNextButton = CCMenuItemLabel::create(
            analyzerNextLabel, this, menu_selector(OasisPopup::onSelectPage)
        );
        if (m_analyzerPrevButton && m_analyzerNextButton) {
            m_analyzerPrevButton->setTag(24);
            m_analyzerNextButton->setTag(25);
            m_analyzerPrevButton->setID("project-oasis-analyzer-prev");
            m_analyzerNextButton->setID("project-oasis-analyzer-next");
            m_analyzerPrevButton->setPosition(ccp(-55.f, 28.f));
            m_analyzerNextButton->setPosition(ccp(55.f, 28.f));
            m_analyzerPrevButton->setVisible(false);
            m_analyzerNextButton->setVisible(false);
            navMenu->addChild(m_analyzerPrevButton);
            navMenu->addChild(m_analyzerNextButton);
        } else {
            m_analyzerPrevButton = nullptr;
            m_analyzerNextButton = nullptr;
        }
    }

    auto analyzerRefreshLabel = CCLabelBMFont::create("REFRESH", "bigFont.fnt");
    if (analyzerRefreshLabel) {
        analyzerRefreshLabel->setScale(0.40f);
        m_analyzerRefreshButton = CCMenuItemLabel::create(
            analyzerRefreshLabel, this, menu_selector(OasisPopup::onSelectPage)
        );
        if (m_analyzerRefreshButton) {
            m_analyzerRefreshButton->setTag(26);
            m_analyzerRefreshButton->setID("project-oasis-analyzer-refresh");
            m_analyzerRefreshButton->setPosition(ccp(0.f, 28.f));
            m_analyzerRefreshButton->setVisible(false);
            navMenu->addChild(m_analyzerRefreshButton);
        }
    }

    refreshObjectInspectorSnapshot();
    refreshPage(static_cast<int>(oasis::OasisPage::Overview));
    auto snapshot = oasis::formatLevelSnapshot(m_objectCount, m_selectedCount, m_triggerCount,
        m_uniqueGroupCount, m_groupedObjectCount, m_groupMembershipCount);
    m_levelStats->setString(snapshot.c_str());
    return true;
}

void OasisPopup::onSelectPage(CCObject* sender) {
    auto node = static_cast<CCNode*>(sender);
    if (!node) return;
    auto const tag = node->getTag();
    if (tag == 5 || tag == 6) {
        auto const pageCount = oasis::groupInspectorPageCount(m_groupSummaries.size(), 7);
        if (tag == 5 && m_groupPage > 0) --m_groupPage;
        if (tag == 6 && m_groupPage + 1 < pageCount) ++m_groupPage;
        refreshPage(4);
        return;
    }
    if (tag == 12) {
        refreshPage(5);
        return;
    }
    if (tag >= 20 && tag <= 23) {
        m_analysisFilter = static_cast<oasis::AnalysisFilter>(tag - 20);
        m_analysisPage = 0;
        refreshPage(5);
        return;
    }
    if (tag == 26) {
        if (refreshAnalyzerSnapshot()) refreshPage(5);
        else FLAlertLayer::create(
            "Project Oasis",
            "The current editor level could not be refreshed. The previous report was kept.",
            "OK"
        )->show();
        return;
    }
    if (tag == 24 || tag == 25) {
        auto const pageCount = oasis::levelAnalysisPageCount(
            m_levelAnalysis, m_analysisFilter, 3
        );
        if (tag == 24 && m_analysisPage > 0) --m_analysisPage;
        if (tag == 25 && m_analysisPage + 1 < static_cast<int>(pageCount)) ++m_analysisPage;
        refreshPage(5);
        return;
    }
    if (tag == 9) {
        selectTriggerObjects();
        return;
    }
    if (tag == 30) {
        auto const current = static_cast<int>(m_objectSearchFilter.type);
        m_objectSearchFilter.type = static_cast<oasis::ObjectTypeFilter>((current + 1) % 3);
        rebuildObjectSearchResults();
        refreshPage(static_cast<int>(oasis::OasisPage::Editor));
        return;
    }
    if (tag == 31) {
        if (m_groupSummaries.empty()) {
            m_objectSearchFilter.requiredGroupId = 0;
        } else {
            std::vector<int> ids;
            ids.reserve(m_groupSummaries.size());
            for (auto const& group : m_groupSummaries) ids.push_back(group.groupId);
            std::sort(ids.begin(), ids.end());
            auto found = std::find(ids.begin(), ids.end(), m_objectSearchFilter.requiredGroupId);
            if (m_objectSearchFilter.requiredGroupId == 0) {
                m_objectSearchFilter.requiredGroupId = ids.front();
            } else if (found == ids.end() || std::next(found) == ids.end()) {
                m_objectSearchFilter.requiredGroupId = 0;
            } else {
                m_objectSearchFilter.requiredGroupId = *std::next(found);
            }
        }
        rebuildObjectSearchResults();
        refreshPage(static_cast<int>(oasis::OasisPage::Editor));
        return;
    }
    if (tag == 32 || tag == 33) {
        auto const pages = oasis::objectSearchPageCount(m_objectSearchResults.size(), 4);
        if (tag == 32 && m_objectSearchPage > 0) --m_objectSearchPage;
        if (tag == 33 && m_objectSearchPage + 1 < static_cast<int>(pages)) ++m_objectSearchPage;
        refreshPage(static_cast<int>(oasis::OasisPage::Editor));
        return;
    }
    if (tag == 34) {
        selectSearchResults();
        return;
    }
    if (tag == 27) {
        if (refreshObjectInspectorSnapshot()) {
            refreshPage(static_cast<int>(oasis::OasisPage::Editor));
        } else {
            FLAlertLayer::create(
                "Project Oasis",
                "The current selection could not be refreshed. The previous inspector view was kept.",
                "OK"
            )->show();
        }
        return;
    }
    if (tag == 28 || tag == 29) {
        auto const pageCount = oasis::objectInspectorPageCount(
            m_objectInspectorRecords.size(), 1
        );
        if (tag == 28 && m_objectInspectorPage > 0) --m_objectInspectorPage;
        if (tag == 29 && m_objectInspectorPage + 1 < static_cast<int>(pageCount)) {
            ++m_objectInspectorPage;
        }
        refreshPage(static_cast<int>(oasis::OasisPage::Editor));
        return;
    }
    if (tag == 10 || tag == 11) {
        auto const pageCount = oasis::triggerInspectorPageCount(
            m_triggerInspector.objectIndices.size(), 4
        );
        if (tag == 10 && m_triggerPage > 0) --m_triggerPage;
        if (tag == 11 && m_triggerPage + 1 < static_cast<int>(pageCount)) ++m_triggerPage;
        refreshPage(static_cast<int>(oasis::OasisPage::Editor));
        return;
    }
    if (tag == 7 || tag == 8) {
        auto const pageCount = oasis::groupMemberPageCount(
            oasis::findGroup(m_groupSummaries, m_selectedGroupId)
                ? oasis::findGroup(m_groupSummaries, m_selectedGroupId)->objectIndices.size()
                : 0,
            12
        );
        if (tag == 7 && m_memberPage > 0) --m_memberPage;
        if (tag == 8 && m_memberPage + 1 < pageCount) ++m_memberPage;
        refreshPage(4);
        return;
    }
    if (tag >= 100 && tag < 107) {
        auto const index = static_cast<std::size_t>(tag - 100);
        if (index < m_groupPageIds.size()) {
            auto const groupId = m_groupPageIds[index];
            if (oasis::selectGroup(
                m_groupSummaries, groupId, m_selectedGroupId, m_memberPage
            )) {
                selectGroupMembers(groupId);
            }
            refreshPage(4);
        }
        return;
    }
    if (tag >= 0 && tag <= 4) refreshPage(tag);
}

void OasisPopup::selectGroupMembers(int groupId) {
    if (!m_editorUI || !m_editorLayer || groupId <= 0) {
        log::warn("Project Oasis: group selection is unavailable because the editor is no longer active.");
        return;
    }

    auto objects = m_editorLayer->getAllObjects();
    if (!objects) {
        FLAlertLayer::create(
            "Project Oasis",
            "The current level objects could not be read. The existing selection was left unchanged.",
            "OK"
        )->show();
        return;
    }

    auto selected = CCArray::create();
    if (!selected) {
        log::warn("Project Oasis: could not allocate a group selection array.");
        return;
    }

    for (unsigned int i = 0; i < objects->count(); ++i) {
        auto object = static_cast<GameObject*>(objects->objectAtIndex(i));
        if (!object || !object->m_groups || object->m_groupCount <= 0) continue;

        auto const count = std::min<int>(object->m_groupCount, 10);
        bool belongsToGroup = false;
        for (int groupIndex = 0; groupIndex < count; ++groupIndex) {
            if (static_cast<int>((*object->m_groups)[groupIndex]) == groupId) {
                belongsToGroup = true;
                break;
            }
        }
        if (belongsToGroup) selected->addObject(object);
    }

    if (selected->count() == 0) {
        FLAlertLayer::create(
            "Project Oasis",
            "No current objects belong to this group. The existing editor selection was left unchanged.",
            "OK"
        )->show();
        return;
    }

    // Only replace the selection after a non-empty live result is ready.
    m_editorUI->deselectAll();
    m_editorUI->selectObjects(selected, true);
    // Keep the live inspector and undo/redo counters synchronized with the new selection.
    if (!refreshObjectInspectorSnapshot()) {
        log::warn("Project Oasis: group selection succeeded, but the inspector snapshot could not be refreshed.");
    }
    log::info("Project Oasis: selected {} objects from group {}.", selected->count(), groupId);
}

void OasisPopup::selectSearchResults() {
    // Refresh before resolving slot indices: editor slots are snapshot positions, not stable IDs.
    if (!refreshObjectInspectorSnapshot()) {
        FLAlertLayer::create(
            "Project Oasis",
            "The current level could not be refreshed. The existing selection was left unchanged.",
            "OK"
        )->show();
        return;
    }
    if (!m_editorUI || !m_editorLayer) return;

    auto objects = m_editorLayer->getAllObjects();
    if (!objects) return;

    constexpr std::size_t pageSize = 4;
    auto const range = oasis::getObjectSearchPageRange(
        m_objectSearchResults.size(), m_objectSearchPage, pageSize
    );
    if (range.pageCount == 0) {
        FLAlertLayer::create("Project Oasis", "No objects match the current search.", "OK")->show();
        refreshPage(static_cast<int>(oasis::OasisPage::Editor));
        return;
    }
    auto selected = CCArray::create();
    if (!selected) return;

    for (auto index = range.begin; index < range.end; ++index) {
        auto const slot = m_objectSearchResults[index].objectIndex;
        if (slot < 0 || static_cast<unsigned int>(slot) >= objects->count()) continue;
        auto object = static_cast<GameObject*>(objects->objectAtIndex(static_cast<unsigned int>(slot)));
        if (object) selected->addObject(object);
    }

    if (selected->count() == 0) {
        FLAlertLayer::create(
            "Project Oasis",
            "No current objects could be resolved for this search page. The existing selection was left unchanged.",
            "OK"
        )->show();
        refreshPage(static_cast<int>(oasis::OasisPage::Editor));
        return;
    }

    m_editorUI->deselectAll();
    m_editorUI->selectObjects(selected, true);
    refreshObjectInspectorSnapshot();
    refreshPage(static_cast<int>(oasis::OasisPage::Editor));
    log::info("Project Oasis: selected {} objects from search page {}.", selected->count(), range.pageIndex + 1);
}

void OasisPopup::selectTriggerObjects() {
    if (!m_editorUI || !m_editorLayer) {
        log::warn("Project Oasis: trigger selection is unavailable because the editor is no longer active.");
        return;
    }

    auto objects = m_editorLayer->getAllObjects();
    if (!objects) {
        FLAlertLayer::create(
            "Project Oasis",
            "The current level objects could not be read. The existing selection was left unchanged.",
            "OK"
        )->show();
        return;
    }

    auto selected = CCArray::create();
    if (!selected) {
        log::warn("Project Oasis: could not allocate a trigger selection array.");
        return;
    }

    for (unsigned int i = 0; i < objects->count(); ++i) {
        auto object = static_cast<GameObject*>(objects->objectAtIndex(i));
        if (object && object->isTrigger()) selected->addObject(object);
    }

    if (selected->count() == 0) {
        FLAlertLayer::create(
            "Project Oasis",
            "No trigger objects were found. The existing editor selection was left unchanged.",
            "OK"
        )->show();
        return;
    }

    m_editorUI->deselectAll();
    m_editorUI->selectObjects(selected, true);
    // Reflect the new selection immediately instead of waiting for manual refresh.
    if (refreshObjectInspectorSnapshot()) {
        refreshPage(static_cast<int>(oasis::OasisPage::Editor));
    } else {
        log::warn("Project Oasis: trigger selection succeeded, but the inspector snapshot could not be refreshed.");
    }
    log::info("Project Oasis: selected {} trigger objects.", selected->count());
}

bool OasisPopup::refreshObjectInspectorSnapshot() {
    if (!m_editorUI || !m_editorLayer) return false;
    auto objects = m_editorLayer->getAllObjects();
    if (!objects) return false;

    auto undoObjects = m_editorLayer->m_undoObjects;
    auto redoObjects = m_editorLayer->m_redoObjects;
    m_undoHistory = oasis::makeUndoHistorySnapshot(
        undoObjects ? std::optional<std::size_t>{undoObjects->count()} : std::nullopt,
        redoObjects ? std::optional<std::size_t>{redoObjects->count()} : std::nullopt
    );

    std::unordered_set<GameObject*> selectedSet;
    auto selectedObjects = m_editorUI->getSelectedObjects();
    if (selectedObjects) {
        for (unsigned int i = 0; i < selectedObjects->count(); ++i) {
            auto object = typeinfo_cast<GameObject*>(selectedObjects->objectAtIndex(i));
            if (object) selectedSet.insert(object);
        }
    }
    if (m_editorUI->m_selectedObject) {
        selectedSet.insert(m_editorUI->m_selectedObject);
    }

    std::vector<oasis::ObjectInspectorRecord> records;
    std::vector<oasis::ObjectInspectorRecord> searchableRecords;
    records.reserve(selectedSet.size());
    searchableRecords.reserve(objects->count());
    for (unsigned int i = 0; i < objects->count(); ++i) {
        auto object = static_cast<GameObject*>(objects->objectAtIndex(i));
        if (!object) continue;

        oasis::ObjectInspectorRecord record;
        record.objectIndex = static_cast<int>(i);
        record.isTrigger = object->isTrigger();
        if (object->m_groups && object->m_groupCount > 0) {
            auto const groupCount = std::min<int>(object->m_groupCount, 10);
            for (int groupIndex = 0; groupIndex < groupCount; ++groupIndex) {
                record.regularGroupIds.push_back(
                    static_cast<int>((*object->m_groups)[groupIndex])
                );
            }
        }
        if (record.isTrigger) {
            if (auto effect = typeinfo_cast<EffectGameObject*>(object)) {
                record.hasEffectTargetGroup = true;
                record.targetGroupId = effect->m_targetGroupID;
            }
        }
        searchableRecords.push_back(record);
        if (selectedSet.find(object) != selectedSet.end()) records.push_back(std::move(record));
    }

    m_objectSearchRecords = oasis::normalizeObjectInspectorRecords(std::move(searchableRecords));
    rebuildObjectSearchResults();
    if (m_hasObjectInspectorSnapshot) {
        m_previousObjectInspectorRecords = m_objectInspectorRecords;
        m_hasPreviousObjectInspectorSnapshot = true;
    }
    m_objectInspectorRecords = oasis::normalizeObjectInspectorRecords(std::move(records));
    m_hasObjectInspectorSnapshot = true;
    m_objectInspectorPage = 0;
    m_selectedCount = static_cast<int>(m_objectInspectorRecords.size());
    return true;
}

void OasisPopup::rebuildObjectSearchResults() {
    m_objectSearchResults = oasis::searchObjects(m_objectSearchRecords, m_objectSearchFilter);
    auto const pages = oasis::objectSearchPageCount(m_objectSearchResults.size(), 4);
    if (pages == 0) m_objectSearchPage = 0;
    else m_objectSearchPage = std::max(0, std::min(m_objectSearchPage, static_cast<int>(pages) - 1));
}

bool OasisPopup::refreshAnalyzerSnapshot() {
    if (!m_editorLayer) return false;
    auto objects = m_editorLayer->getAllObjects();
    if (!objects) return false;

    std::vector<oasis::GroupAssignment> groupAssignments;
    std::vector<oasis::TriggerTargetAssignment> triggerTargets;
    std::vector<int> triggerObjectIndices;
    auto const objectCount = static_cast<int>(objects->count());
    for (unsigned int i = 0; i < objects->count(); ++i) {
        auto object = static_cast<GameObject*>(objects->objectAtIndex(i));
        if (!object) continue;
        if (object->isTrigger()) {
            triggerObjectIndices.push_back(static_cast<int>(i));
            if (auto effect = typeinfo_cast<EffectGameObject*>(object)) {
                if (effect->m_targetGroupID > 0) {
                    triggerTargets.push_back({
                        static_cast<int>(i), effect->m_targetGroupID
                    });
                }
            }
        }
        if (object->m_groups && object->m_groupCount > 0) {
            auto const count = std::min<int>(object->m_groupCount, 10);
            for (int groupIndex = 0; groupIndex < count; ++groupIndex) {
                auto const groupId = static_cast<int>((*object->m_groups)[groupIndex]);
                // Preserve non-positive IDs for the diagnostics pass.
                groupAssignments.push_back({static_cast<int>(i), groupId});
            }
        }
    }

    // Keep every group-driven UI surface on the same live level snapshot.
    m_groupSummaries = oasis::analyzeGroups(groupAssignments);
    if (m_objectSearchFilter.requiredGroupId > 0
        && oasis::findGroup(m_groupSummaries, m_objectSearchFilter.requiredGroupId) == nullptr) {
        m_objectSearchFilter.requiredGroupId = 0;
    }
    auto const groupPages = oasis::groupInspectorPageCount(m_groupSummaries.size(), 7);
    m_groupPage = groupPages == 0
        ? 0
        : std::max(0, std::min(m_groupPage, groupPages - 1));
    if (oasis::findGroup(m_groupSummaries, m_selectedGroupId) == nullptr) {
        m_selectedGroupId = m_groupSummaries.empty() ? 0 : m_groupSummaries.front().groupId;
        m_memberPage = 0;
    }
    // A changed group filter must immediately affect the visible search results.
    rebuildObjectSearchResults();

    m_groupDiagnostics = oasis::diagnoseGroups(groupAssignments, objectCount);
    m_triggerTargets = oasis::analyzeTriggerTargets(triggerTargets, groupAssignments);
    m_triggerInspector = oasis::analyzeTriggers(std::move(triggerObjectIndices));
    m_levelAnalysis = oasis::analyzeLevel(m_groupDiagnostics, m_triggerTargets);
    m_analysisPage = 0;
    return true;
}

void OasisPopup::refreshPage(int page) {
    if (page == 5) {
        if (m_objectSearchInput) m_objectSearchInput->setVisible(false);
        if (m_objectTypeButton) m_objectTypeButton->setVisible(false);
        if (m_objectGroupButton) m_objectGroupButton->setVisible(false);
        if (m_searchPrevButton) m_searchPrevButton->setVisible(false);
        if (m_searchNextButton) m_searchNextButton->setVisible(false);
        if (m_selectSearchResultsButton) m_selectSearchResultsButton->setVisible(false);
        if (m_selectTriggersButton) m_selectTriggersButton->setVisible(false);
        if (m_objectPrevButton) m_objectPrevButton->setVisible(false);
        if (m_objectNextButton) m_objectNextButton->setVisible(false);
        if (m_objectRefreshButton) m_objectRefreshButton->setVisible(false);
        if (m_levelStats) m_levelStats->setVisible(false);
        if (m_pageDescription) m_pageDescription->setVisible(true);
        if (m_groupDetail) m_groupDetail->setVisible(false);
        if (m_groupDiagnosticsLabel) m_groupDiagnosticsLabel->setVisible(false);
        for (auto button : m_groupSelectButtons) {
            if (button) button->setVisible(false);
        }
        if (m_groupPrevButton) m_groupPrevButton->setVisible(false);
        if (m_groupNextButton) m_groupNextButton->setVisible(false);
        if (m_memberPrevButton) m_memberPrevButton->setVisible(false);
        if (m_memberNextButton) m_memberNextButton->setVisible(false);
        if (m_triggerPrevButton) m_triggerPrevButton->setVisible(false);
        if (m_triggerNextButton) m_triggerNextButton->setVisible(false);
        if (m_objectPrevButton) m_objectPrevButton->setVisible(false);
        if (m_objectNextButton) m_objectNextButton->setVisible(false);
        if (m_objectRefreshButton) m_objectRefreshButton->setVisible(false);
        for (std::size_t i = 0; i < m_analyzerFilterButtons.size(); ++i) {
            auto button = m_analyzerFilterButtons[i];
            if (!button) continue;
            button->setVisible(true);
            button->setColor(static_cast<int>(m_analysisFilter) == static_cast<int>(i)
                ? ccc3(255, 220, 90) : ccc3(255, 255, 255));
        }
        auto const analyzerPages = oasis::levelAnalysisPageCount(
            m_levelAnalysis, m_analysisFilter, 3
        );
        if (m_analyzerPrevButton) {
            m_analyzerPrevButton->setVisible(analyzerPages > 1);
            m_analyzerPrevButton->setEnabled(m_analysisPage > 0);
        }
        if (m_analyzerNextButton) {
            m_analyzerNextButton->setVisible(analyzerPages > 1);
            m_analyzerNextButton->setEnabled(
                m_analysisPage + 1 < static_cast<int>(analyzerPages)
            );
        }
        if (m_analyzerRefreshButton) m_analyzerRefreshButton->setVisible(true);
        if (m_pageTitle) m_pageTitle->setString("LEVEL ANALYZER");
        if (m_pageDescription) {
            m_pageDescription->setScale(0.38f);
            auto report = oasis::formatLevelAnalysisPage(
                m_levelAnalysis, m_analysisFilter, static_cast<std::size_t>(m_analysisPage), 3
            );
            m_pageDescription->setString(report.c_str());
        }
        return;
    }
    for (auto button : m_analyzerFilterButtons) {
        if (button) button->setVisible(false);
    }
    if (m_analyzerPrevButton) m_analyzerPrevButton->setVisible(false);
    if (m_analyzerNextButton) m_analyzerNextButton->setVisible(false);
    if (m_analyzerRefreshButton) m_analyzerRefreshButton->setVisible(false);
    if (page == 4) {
        if (m_objectSearchInput) m_objectSearchInput->setVisible(false);
        if (m_objectTypeButton) m_objectTypeButton->setVisible(false);
        if (m_objectGroupButton) m_objectGroupButton->setVisible(false);
        if (m_searchPrevButton) m_searchPrevButton->setVisible(false);
        if (m_searchNextButton) m_searchNextButton->setVisible(false);
        if (m_selectSearchResultsButton) m_selectSearchResultsButton->setVisible(false);
        if (m_selectTriggersButton) m_selectTriggersButton->setVisible(false);
        if (m_levelStats) m_levelStats->setVisible(false);
        if (m_pageDescription) m_pageDescription->setVisible(false);
        if (m_groupDetail) m_groupDetail->setVisible(true);
        if (m_groupDiagnosticsLabel) m_groupDiagnosticsLabel->setVisible(true);
        if (m_pageTitle) m_pageTitle->setString("GROUP INSPECTOR");
        m_groupPageIds = oasis::groupIdsOnPage(m_groupSummaries, m_groupPage, 7);
        if (!m_groupPageIds.empty()
            && std::find(m_groupPageIds.begin(), m_groupPageIds.end(), m_selectedGroupId)
                == m_groupPageIds.end()) {
            oasis::selectGroup(
                m_groupSummaries, m_groupPageIds.front(),
                m_selectedGroupId, m_memberPage
            );
        }
        for (std::size_t i = 0; i < m_groupSelectButtons.size(); ++i) {
            auto const visible = i < m_groupPageIds.size();
            auto button = m_groupSelectButtons[i];
            if (!button) continue;
            button->setVisible(visible);
            if (!visible) continue;
            auto const* group = oasis::findGroup(m_groupSummaries, m_groupPageIds[i]);
            auto label = "G " + std::to_string(m_groupPageIds[i])
                + " (" + std::to_string(group ? group->objectCount : 0) + ")";
            button->setString(label.c_str());
            button->setEnabled(true);
            button->setColor(m_groupPageIds[i] == m_selectedGroupId
                ? ccc3(255, 220, 90) : ccc3(255, 255, 255));
        }
        if (m_groupDetail) {
            auto detail = m_groupSummaries.empty()
                ? std::string("GROUP INSPECTOR | No regular groups found.")
                : oasis::formatGroupDetail(
                    m_groupSummaries, m_selectedGroupId, m_memberPage, 12
                );
            m_groupDetail->setString(detail.c_str());
            auto diagnostics = oasis::formatGroupDiagnostics(m_groupDiagnostics);
            m_groupDiagnosticsLabel->setString(diagnostics.c_str());
        }
        auto const groupPageCount = oasis::groupInspectorPageCount(m_groupSummaries.size(), 7);
        auto const* selected = oasis::findGroup(m_groupSummaries, m_selectedGroupId);
        auto const memberPageCount = oasis::groupMemberPageCount(
            selected ? selected->objectIndices.size() : 0, 12
        );
        auto const hasMultipleGroupPages = groupPageCount > 1;
        auto const hasMultipleMemberPages = memberPageCount > 1;
        if (m_groupPrevButton) {
            m_groupPrevButton->setVisible(hasMultipleGroupPages);
            m_groupPrevButton->setEnabled(m_groupPage > 0);
        }
        if (m_groupNextButton) {
            m_groupNextButton->setVisible(hasMultipleGroupPages);
            m_groupNextButton->setEnabled(m_groupPage + 1 < groupPageCount);
        }
        if (m_memberPrevButton) {
            m_memberPrevButton->setVisible(hasMultipleMemberPages);
            m_memberPrevButton->setEnabled(m_memberPage > 0);
        }
        if (m_memberNextButton) {
            m_memberNextButton->setVisible(hasMultipleMemberPages);
            m_memberNextButton->setEnabled(m_memberPage + 1 < memberPageCount);
        }
        return;
    }
    if (m_pageDescription) m_pageDescription->setScale(0.48f);
    if (m_levelStats) m_levelStats->setVisible(true);
    if (m_pageDescription) m_pageDescription->setVisible(true);
    if (m_groupDetail) m_groupDetail->setVisible(false);
    if (m_groupDiagnosticsLabel) m_groupDiagnosticsLabel->setVisible(false);
    for (auto button : m_groupSelectButtons) {
        if (button) button->setVisible(false);
    }
    if (m_groupPrevButton) m_groupPrevButton->setVisible(false);
    if (m_groupNextButton) m_groupNextButton->setVisible(false);
    if (m_memberPrevButton) m_memberPrevButton->setVisible(false);
    if (m_memberNextButton) m_memberNextButton->setVisible(false);
    if (m_selectTriggersButton) {
        m_selectTriggersButton->setVisible(page == static_cast<int>(oasis::OasisPage::Editor));
        m_selectTriggersButton->setEnabled(m_triggerInspector.objectIndices.size() > 0);
    }
    if (m_triggerPrevButton) m_triggerPrevButton->setVisible(false);
    if (m_triggerNextButton) m_triggerNextButton->setVisible(false);
    if (m_objectPrevButton) m_objectPrevButton->setVisible(false);
    if (m_objectNextButton) m_objectNextButton->setVisible(false);
    if (m_objectRefreshButton) m_objectRefreshButton->setVisible(false);
    if (m_objectSearchInput) m_objectSearchInput->setVisible(false);
    if (m_objectTypeButton) m_objectTypeButton->setVisible(false);
    if (m_objectGroupButton) m_objectGroupButton->setVisible(false);
    if (m_searchPrevButton) m_searchPrevButton->setVisible(false);
    if (m_searchNextButton) m_searchNextButton->setVisible(false);
    if (m_selectSearchResultsButton) m_selectSearchResultsButton->setVisible(false);
    auto const content = oasis::getPageContent(static_cast<oasis::OasisPage>(page));
    if (page == static_cast<int>(oasis::OasisPage::Editor) && m_pageDescription) {
        if (m_pageTitle) m_pageTitle->setString(content.title);
        if (m_levelStats) m_levelStats->setVisible(false);
        m_pageDescription->setScale(0.30f);
        if (m_selectTriggersButton) {
            m_selectTriggersButton->setVisible(true);
            m_selectTriggersButton->setEnabled(!m_triggerInspector.objectIndices.empty());
        }
        if (m_objectPrevButton) m_objectPrevButton->setVisible(true);
        if (m_objectNextButton) m_objectNextButton->setVisible(true);
        if (m_objectRefreshButton) m_objectRefreshButton->setVisible(true);
        auto const objectPages = oasis::objectInspectorPageCount(
            m_objectInspectorRecords.size(), 1
        );
        if (m_objectPrevButton) m_objectPrevButton->setEnabled(m_objectInspectorPage > 0);
        if (m_objectNextButton) {
            m_objectNextButton->setEnabled(
                m_objectInspectorPage + 1 < static_cast<int>(objectPages)
            );
        }
        if (m_objectSearchInput) m_objectSearchInput->setVisible(true);
        if (m_objectTypeButton) {
            m_objectTypeButton->setVisible(true);
            constexpr char const* typeNames[] = { "TYPE: ALL", "TYPE: OBJECTS", "TYPE: TRIGGERS" };
            m_objectTypeButton->setString(typeNames[static_cast<int>(m_objectSearchFilter.type)]);
        }
        if (m_objectGroupButton) {
            m_objectGroupButton->setVisible(true);
            auto groupText = m_objectSearchFilter.requiredGroupId > 0
                ? "GROUP: " + std::to_string(m_objectSearchFilter.requiredGroupId)
                : std::string("GROUP: ALL");
            m_objectGroupButton->setString(groupText.c_str());
        }
        auto const searchPages = oasis::objectSearchPageCount(m_objectSearchResults.size(), 4);
        if (m_searchPrevButton) {
            m_searchPrevButton->setVisible(searchPages > 1);
            m_searchPrevButton->setEnabled(m_objectSearchPage > 0);
        }
        if (m_searchNextButton) {
            m_searchNextButton->setVisible(searchPages > 1);
            m_searchNextButton->setEnabled(m_objectSearchPage + 1 < static_cast<int>(searchPages));
        }
        if (m_selectSearchResultsButton) {
            m_selectSearchResultsButton->setVisible(!m_objectSearchResults.empty());
            m_selectSearchResultsButton->setEnabled(!m_objectSearchResults.empty());
        }
        auto searchReport = oasis::formatObjectSearchPage(m_objectSearchResults, m_objectSearchPage, 4);
        auto description = std::string(content.description) + "\n\n"
            + searchReport + "\n\n"
            + oasis::formatObjectInspectorSummary(
                oasis::summarizeObjectInspectorRecords(m_objectInspectorRecords)
            ) + "\n"
            + (!m_hasPreviousObjectInspectorSnapshot
                ? std::string("SNAPSHOT DIFF: refresh again to compare with the previous selection.")
                : oasis::formatObjectInspectorDiff(
                    oasis::compareObjectInspectorSnapshots(
                        m_previousObjectInspectorRecords, m_objectInspectorRecords
                    )
                )) + "\n"
            + oasis::formatObjectInspectorPage(
                m_objectInspectorRecords, m_objectInspectorPage, 1
            )
            + "\n\n" + oasis::formatTriggerInspector(m_triggerInspector, m_triggerPage, 4)
            + "\n" + oasis::formatTriggerTargets(m_triggerTargets, 2)
            + "\n\n" + oasis::formatUndoHistoryStatus(m_undoHistory);
        m_pageDescription->setString(description.c_str());
        auto const pageCount = oasis::triggerInspectorPageCount(
            m_triggerInspector.objectIndices.size(), 4
        );
        if (m_triggerPrevButton) {
            m_triggerPrevButton->setVisible(pageCount > 1);
            m_triggerPrevButton->setEnabled(m_triggerPage > 0);
        }
        if (m_triggerNextButton) {
            m_triggerNextButton->setVisible(pageCount > 1);
            m_triggerNextButton->setEnabled(m_triggerPage + 1 < static_cast<int>(pageCount));
        }
        return;
    }
    if (m_pageTitle) {
        m_pageTitle->setString(content.title);
    }
    if (m_pageDescription) {
        m_pageDescription->setString(content.description);
    }
}

OasisPopup* OasisPopup::create(int objectCount, int selectedCount, int triggerCount,
    int uniqueGroupCount, int groupedObjectCount, int groupMembershipCount,
    std::vector<oasis::GroupSummary> groupSummaries,
    oasis::GroupDiagnostics groupDiagnostics,
    oasis::TriggerInspector triggerInspector,
    oasis::TriggerTargetInspector triggerTargets,
    oasis::LevelAnalysisReport levelAnalysis,
    EditorUI* editorUI, LevelEditorLayer* editorLayer) {
    auto ret = new OasisPopup();
    if (ret && ret->init(objectCount, selectedCount, triggerCount,
        uniqueGroupCount, groupedObjectCount, groupMembershipCount,
        std::move(groupSummaries), std::move(groupDiagnostics),
        std::move(triggerInspector), std::move(triggerTargets),
        std::move(levelAnalysis), editorUI, editorLayer)) {
        ret->autorelease();
        return ret;
    }

    delete ret;
    return nullptr;
}
