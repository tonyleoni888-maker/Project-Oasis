#include "OasisPopup.hpp"
#include "OasisPageModel.hpp"

#include <Geode/Geode.hpp>

using namespace geode::prelude;

bool OasisPopup::init(int objectCount, int selectedCount, int triggerCount,
    int uniqueGroupCount, int groupedObjectCount, int groupMembershipCount,
    std::vector<oasis::GroupSummary> groupSummaries) {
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
    m_pageDescription->setPosition(ccp(size.width / 2.f, size.height / 2.f - 12.f));
    m_mainLayer->addChild(m_pageDescription);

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
    };
    constexpr char const* ids[] = {
        "project-oasis-tab-overview",
        "project-oasis-tab-editor",
        "project-oasis-tab-art",
        "project-oasis-tab-pipeline",
        "project-oasis-tab-groups",
    };

    for (int i = 0; i < 5; ++i) {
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

        button->setTag(i);
        button->setID(ids[i]);
        button->setPosition(ccp(-160.f + static_cast<float>(i) * 80.f, -100.f));
        navMenu->addChild(button);
    }

    refreshPage(static_cast<int>(oasis::OasisPage::Overview));
    auto snapshot = oasis::formatLevelSnapshot(m_objectCount, m_selectedCount, m_triggerCount,
        m_uniqueGroupCount, m_groupedObjectCount, m_groupMembershipCount);
    m_levelStats->setString(snapshot.c_str());
    return true;
}

void OasisPopup::onSelectPage(CCObject* sender) {
    auto node = static_cast<CCNode*>(sender);
    if (!node) {
        return;
    }
    refreshPage(node->getTag());
}

void OasisPopup::refreshPage(int page) {
    if (page == 4) {\n        if (m_pageTitle) m_pageTitle->setString("GROUP INSPECTOR");\n        if (m_pageDescription) {\n            auto report = oasis::formatGroupInspector(m_groupSummaries);\n            m_pageDescription->setString(report.c_str());\n        }\n        return;\n    }\n    auto const content = oasis::getPageContent(static_cast<oasis::OasisPage>(page));
    if (m_pageTitle) {
        m_pageTitle->setString(content.title);
    }
    if (m_pageDescription) {
        m_pageDescription->setString(content.description);
    }
}

OasisPopup* OasisPopup::create(int objectCount, int selectedCount, int triggerCount,
    int uniqueGroupCount, int groupedObjectCount, int groupMembershipCount,\n    std::vector<oasis::GroupSummary> groupSummaries) {
    auto ret = new OasisPopup();
    if (ret && ret->init(objectCount, selectedCount, triggerCount,
        uniqueGroupCount, groupedObjectCount, groupMembershipCount,\n        std::move(groupSummaries))) {
        ret->autorelease();
        return ret;
    }

    delete ret;
    return nullptr;
}
